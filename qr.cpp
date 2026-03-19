#include <benchmark/benchmark.h>
#include <vector>
#include <experimental/simd>
#include <algorithm>
#include <numeric>
#include <memory_resource>

static void naive_qr(benchmark::State& state) {
    int n = state.range(0);
    double* A = new double[n*n];
    for (int i = 0; i < n*n;i++) {
        A[i] = i *i + i;
    }
    for (auto _ : state) {
        double norm, in_pro;
        for (int i = 1; i < n;i++) {
            for (int j = 0; j < i;j++) {
                norm = 0.0;
                in_pro = 0.0;
                for (int k = 0; k < n;k++) {
                    // store previous Gram-Schmidt in A
                    norm += A[k * n + j] * A[k * n + j];
                    in_pro += A[k * n + i] * A[k * n + j];
                }
                double coef = in_pro / norm;
                for (int k = 0;k < n;k++) {
                    A[k* n + i] -= coef * A[k * n + j];
                }
            }
        }
    }
    for (int i = 0; i <n;i++) {
        for (int j = i + 1; j < n;j++) {
            double pro= 0.0;
            for (int k = 0; k < n;k++) {
                pro += A[k * n + i] * A[k * n + j];
            }
            if (abs(pro) > 1e-4 * n) {
                std::cout << pro << std::endl;
            }
        }
    }
}

void reorder_qr(benchmark::State& state) {
    int n = state.range(0);
    double* A = new double[n*n];
    for (int i = 0; i < n*n;i++) {
        A[i] = i *i + i;
    }
    for (int i = 0; i < n;i++) {
        for (int j = 0; j < n;j++) {
            std::swap(A[i * n + j], A[j * n + i]);
        }
    }
    for (auto _ : state) {
        double norm, in_pro;
        for (int i = 1; i < n;i++) {
            for (int j = 0; j < i;j++) {
                norm = 0.0;
                in_pro = 0.0;
                for (int k = 0; k < n;k++) {
                    // store previous Gram-Schmidt in A
                    norm += A[j * n + k] * A[j * n + k];
                    in_pro += A[j * n + k] * A[i * n + k];
                }
                double coef = in_pro / norm;
                for (int k = 0;k < n;k++) {
                    A[i* n + k] -= coef * A[j * n + k];
                }
            }
        }
    }
    for (int i = 0; i <n;i++) {
        for (int j = i + 1; j < n;j++) {
            double pro= 0.0;
            for (int k = 0; k < n;k++) {
                pro += A[i * n + k] * A[j * n + k];
            }
            if (abs(pro) > 1e-4 * n) {
                std::cout << pro << std::endl;
            }
        }
    }
}

void simd_qr(benchmark::State& state) {
    int n = state.range(0);
    double* A = new double[n*n];
    for (int i = 0; i < n*n;i++) {
        A[i] = i*i + i;
    }
    for (int i = 0; i < n;i++) {
        for (int j = 0; j < n;j++) {
            std::swap(A[i * n + j], A[j * n + i]);
        }
    }
    //double norm, in_pro;
    constexpr std::size_t K = 2;
    //std::experimental::parallelism_v2::fixed_size_simd<double, 2>;
    using Type = std::experimental::native_simd<double>;
    for (auto _ : state) {
        for (int i = 1; i < n;i++) {
            for (int j = 0; j < i;j++) {
                Type norm(0.0);
                Type in_pro(0.0);
                for (int k = 0; k < n;k+=K) {
                    // store previous Gram-Schmidt in A
                    Type va(&A[j * n + k], std::experimental::element_aligned);
                    Type vb(&A[i * n + k], std::experimental::element_aligned);
                    norm += va * va;
                    in_pro += va * vb;
                }
                double coef = std::experimental::reduce(in_pro) / std::experimental::reduce(norm);
                for (int k = 0; k < n; k += K) {
                    Type vi(&A[i * n + k], std::experimental::element_aligned);
                    Type vj(&A[j * n + k], std::experimental::element_aligned);
                    vi -= coef * vj;
                    vi.copy_to(&A[i * n + k], std::experimental::element_aligned);
                }
            }
        }
    }
    for (int i = 0; i <n;i++) {
        for (int j = i + 1; j < n;j++) {
            double pro= 0.0;
            for (int k = 0; k < n;k++) {
                pro += A[i * n + k] * A[j * n + k];
            }
            if (abs(pro) > 1e-4* n) {
                std::cout << pro << std::endl;
            }
        }
    }
}

void simd_qr_reduce_later(benchmark::State& state) {
    int n = state.range(0);
    double* A = new double[n*n];
    for (int i = 0; i < n*n;i++) {
        A[i] = i*i + i;
    }
    for (int i = 0; i < n;i++) {
        for (int j = 0; j < n;j++) {
            std::swap(A[i * n + j], A[j * n + i]);
        }
    }
    constexpr std::size_t K = 2;
    //std::experimental::parallelism_v2::fixed_size_simd<double, 2>;
    using Type = std::experimental::native_simd<double>;

    for (auto _ : state) {
        for (int i = 1; i < n;i++) {
            for (int j = 0; j < i;j++) {
                Type norm(0), in_pro(0);
                for (int k = 0; k < n;k+=K) {
                    // store previous Gram-Schmidt in A
                    Type va(&A[j * n + k], std::experimental::element_aligned);
                    Type vb(&A[i * n + k], std::experimental::element_aligned);
                    norm += va * va;
                    in_pro += va * vb;
                }
                double coef = std::experimental::reduce(in_pro) / std::experimental::reduce(norm);
                for (int k = 0; k < n; k += K) {
                    Type vi(&A[i * n + k], std::experimental::element_aligned);
                    Type vj(&A[j * n + k], std::experimental::element_aligned);
                    vi -= coef * vj;
                    vi.copy_to(&A[i * n + k], std::experimental::element_aligned);
                }
            }
        }
    }
    for (int i = 0; i <n;i++) {
        for (int j = i + 1; j < n;j++) {
            double pro= 0.0;
            for (int k = 0; k < n;k++) {
                pro += A[i * n + k] * A[j * n + k];
            }
            if (abs(pro) > 1e-4* n) {
                std::cout << pro << std::endl;
            }
        }
    }
}

void simd_qr_unroll(benchmark::State& state) {
    int n = state.range(0);
    double* A = new double[n*n];
    for (int i = 0; i < n*n;i++) {
        A[i] = i*i + i;
    }
    for (int i = 0; i < n;i++) {
        for (int j = 0; j < n;j++) {
            std::swap(A[i * n + j], A[j * n + i]);
        }
    }
    double norm, in_pro;
    constexpr std::size_t K = 6;
    //std::experimental::parallelism_v2::fixed_size_simd<double, 2>;
    using Type = std::experimental::native_simd<double>;
    for (auto _ : state) {
        for (int i = 1; i < n;i++) {
            for (int j = 0; j < i;j++) {
                Type norm(0), in_pro(0), norm1(0), in_pro1(0), norm2(0), in_pro2(0);
                for (int k = 0; k < n;k+=K) {
                    // store previous Gram-Schmidt in A
                    Type va(&A[j * n + k], std::experimental::element_aligned);
                    Type vb(&A[i * n + k], std::experimental::element_aligned);
                    Type vc(&A[j * n + k + 2], std::experimental::element_aligned);
                    Type vd(&A[i * n + k + 2], std::experimental::element_aligned);
                    Type ve(&A[j * n + k + 4], std::experimental::element_aligned);
                    Type vf(&A[i * n + k + 4], std::experimental::element_aligned);
                    norm += va * va;
                    in_pro += va * vb;

                    norm1 += vc * vc;
                    in_pro1 += vc * vd;

                    norm2 += ve * ve;
                    in_pro2 += ve * vf;
                }
                norm += (norm1 + norm2);
                in_pro += (in_pro1 + in_pro2);
                double coef = (std::experimental::reduce(in_pro))
                 / (std::experimental::reduce(norm));
                for (int k = 0; k < n; k += K) {
                    Type vi1(&A[i * n + k], std::experimental::element_aligned);
                    Type vj1(&A[j * n + k], std::experimental::element_aligned);
                    Type vi2(&A[i * n + k + 2], std::experimental::element_aligned);
                    Type vj2(&A[j * n + k + 2], std::experimental::element_aligned);
                    Type vi3(&A[i * n + k + 4], std::experimental::element_aligned);
                    Type vj3(&A[j * n + k + 4], std::experimental::element_aligned);

                    vi1 -= coef * vj1;
                    vi2 -= coef * vj2;
                    vi3 -= coef * vj3;
                    vi1.copy_to(&A[i * n + k], std::experimental::element_aligned);
                    vi2.copy_to(&A[i * n + k + 2], std::experimental::element_aligned);
                    vi3.copy_to(&A[i * n + k + 4], std::experimental::element_aligned);
                }
            }
        }
    }
    // for (int i = 0; i <n;i++) {
    //     for (int j = i + 1; j < n;j++) {
    //         double pro= 0.0;
    //         for (int k = 0; k < n;k++) {
    //             pro += A[i * n + k] * A[j * n + k];
    //         }
    //         if (abs(pro) > 1e-4* n) {
    //             //std::cout << pro << std::endl;
    //         }
    //     }
    // }
}

//BENCHMARK(naive_qr)->Arg(10)->Arg(100);
//BENCHMARK(reorder_qr)->Arg(10)->Arg(100);
BENCHMARK(simd_qr)->Arg(50)->Arg(100);
//BENCHMARK(simd_qr_reduce_later)->Arg(10)->Arg(100);
BENCHMARK(simd_qr_unroll)->Arg(50)->Arg(100);
BENCHMARK_MAIN();
