#include <benchmark/benchmark.h>
#include <vector>
#include <experimental/simd>
#include <algorithm>
#include <numeric>
#include <memory_resource>
#include <random>

template <typename T>
void unroll_helper_help(std::size_t&& idx, 
    std::experimental::native_simd<T>* norm, 
    std::experimental::native_simd<T>* in_pro, int& n, int& i, int& j, int& k, double* A) {
        using Type = std::experimental::native_simd<T>;
        Type va(&A[i * n + k + idx], std::experimental::element_aligned);
        Type vb(&A[j * n + k + idx], std::experimental::element_aligned);
        norm[idx / 2] += va * va;
        in_pro[idx / 2] += va * vb;
}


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
    // for (int i = 0; i <n;i++) {
    //     for (int j = i + 1; j < n;j++) {
    //         double pro= 0.0;
    //         for (int k = 0; k < n;k++) {
    //             pro += A[i * n + k] * A[j * n + k];
    //         }
    //         if (abs(pro) > 1e-4 * n) {
    //             std::cout << pro << std::endl;
    //         }
    //     }
    // }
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
            double pro= 0.0, norm = 0.0;
            for (int k = 0; k < n;k++) {
                pro += A[i * n + k] * A[j * n + k];
                norm += A[i * n + k] * A[i * n + k];
            }
            //std::cout << pro << std::endl;
            if (abs(pro) > 1e-4) {
               std::cout << pro << std::endl;
            }
        }
    }
    // for (int i = 0; i < n;i++) {
    //     for (int j = 0;j < n;j++) {
    //         printf("%0.2f ",A[i * n + j]);
    //     }
    //     printf("\n");
    // }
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
                //std::cout << pro << std::endl;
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
    //double norm, in_pro;
    constexpr std::size_t K = 10;
    //std::experimental::parallelism_v2::fixed_size_simd<double, 2>;
    using Type = std::experimental::native_simd<double>;
    for (auto _ : state) {
        for (int i = 1; i < n;i++) {
            for (int j = 0; j < i;j++) {
                Type norm(0), in_pro(0), norm1(0), in_pro1(0), norm2(0), in_pro2(0), 
                    norm3(0), in_pro3(0), norm4(0), in_pro4(0);
                for (int k = 0; k < n;k+=K) {
                    // store previous Gram-Schmidt in A
                    Type va(&A[j * n + k], std::experimental::element_aligned);
                    Type vb(&A[i * n + k], std::experimental::element_aligned);
                    Type vc(&A[j * n + k + 2], std::experimental::element_aligned);
                    Type vd(&A[i * n + k + 2], std::experimental::element_aligned);
                    Type ve(&A[j * n + k + 4], std::experimental::element_aligned);
                    Type vf(&A[i * n + k + 4], std::experimental::element_aligned);
                    Type vg(&A[j * n + k + 6], std::experimental::element_aligned);
                    Type vh(&A[i * n + k + 6], std::experimental::element_aligned);
                    Type vi(&A[j * n + k + 6], std::experimental::element_aligned);
                    Type vj(&A[i * n + k + 6], std::experimental::element_aligned);
                    norm += va * va;
                    in_pro += va * vb;

                    norm1 += vc * vc;
                    in_pro1 += vc * vd;

                    norm2 += ve * ve;
                    in_pro2 += ve * vf;

                    norm3 += vg * vg;
                    in_pro3 += vg * vh;

                    norm3 += vi * vi;
                    in_pro3 += vi * vj;
                }
                norm += (norm1 + norm2 + norm3 + norm4);
                in_pro += (in_pro1 + in_pro2 + in_pro3 + in_pro4);
                double coef = (std::experimental::reduce(in_pro))
                 / (std::experimental::reduce(norm));
                for (int k = 0; k < n; k += K) {
                    Type vi1(&A[i * n + k], std::experimental::element_aligned);
                    Type vj1(&A[j * n + k], std::experimental::element_aligned);
                    Type vi2(&A[i * n + k + 2], std::experimental::element_aligned);
                    Type vj2(&A[j * n + k + 2], std::experimental::element_aligned);
                    Type vi3(&A[i * n + k + 4], std::experimental::element_aligned);
                    Type vj3(&A[j * n + k + 4], std::experimental::element_aligned);
                    Type vi4(&A[i * n + k + 6], std::experimental::element_aligned);
                    Type vj4(&A[j * n + k + 6], std::experimental::element_aligned);
                    Type vi5(&A[i * n + k + 8], std::experimental::element_aligned);
                    Type vj5(&A[j * n + k + 8], std::experimental::element_aligned);

                    vi1 -= coef * vj1;
                    vi2 -= coef * vj2;
                    vi3 -= coef * vj3;
                    vi4 -= coef * vj4;
                    vi5 -= coef * vj5;
                    vi1.copy_to(&A[i * n + k], std::experimental::element_aligned);
                    vi2.copy_to(&A[i * n + k + 2], std::experimental::element_aligned);
                    vi3.copy_to(&A[i * n + k + 4], std::experimental::element_aligned);
                    vi4.copy_to(&A[i * n + k + 6], std::experimental::element_aligned);
                    vi5.copy_to(&A[i * n + k + 8], std::experimental::element_aligned);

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
            if (abs(pro) > 1e-12* n) {
                //std::cout << pro << std::endl;
            }
        }
    }
}

template <size_t Jump, size_t... Is>
constexpr auto make_jump_sequence(std::index_sequence<Is...>) {
    return std::index_sequence<(Is * Jump)...>{};
}


// using lambdas, or function call doesnt make much difference, as expected.
template <size_t... I, size_t... Is, typename T>
void unroll_helper(std::index_sequence<I...>, std::index_sequence<Is...>,
    std::experimental::native_simd<T>* norm, 
    std::experimental::native_simd<T>* in_pro, int& n, int& i, int& j, int& k, double* A) {
        //(unroll_helper_help(I, norm, in_pro, n, i, j, k, A), ... );
        using Type = std::experimental::native_simd<T>;
        constexpr std::size_t size = Type::size();
        auto f = [&](std::size_t idx, std::size_t idx1)
        {
                Type va(&A[j * n + k + idx], std::experimental::element_aligned);
                Type vb(&A[i * n + k + idx], std::experimental::element_aligned);
                norm[idx1] += va * va;
                in_pro[idx1] += va * vb;
            };
        (f(I, Is), ...);

    }

// N represents the size of native simd used for type T it stores
// K represents # of unrolling
template <std::size_t K, typename T>
void unroll(std::experimental::native_simd<T>* norm,
    std::experimental::native_simd<T>* in_pro, T* A, int& n, int& i, int& j, int& k) {
    constexpr std::size_t size = std::experimental::native_simd<T>::size();
    auto seq = std::make_index_sequence<K>{};
    using Idx = decltype(make_jump_sequence<size>(seq));
    unroll_helper(Idx{}, seq, norm, in_pro, n, i, j, k, A);

}

template<std::size_t... Is, typename T>
void unroll_s2_helper(std::index_sequence<Is...>, 
    double* A, int& n, int& i, int& j, int& k, T& coef) {
    using Type = std::experimental::native_simd<T>;
    auto f = [&](std::size_t idx) {
        Type vj(&A[j * n + k + idx], std::experimental::element_aligned);
        Type vi(&A[i * n + k + idx], std::experimental::element_aligned);
        vi -= coef * vj;
        vi.copy_to(&A[i * n + k + idx], std::experimental::element_aligned);
   };
    (f(Is), ...);
}

template <std::size_t K, typename T>
void unroll_s2(double* A, int& n, int& i, int& j, int& k, T& coef) {
    constexpr std::size_t size = std::experimental::native_simd<T>::size();
    using Idx = decltype(make_jump_sequence<size>(std::make_index_sequence<K>{}));
    unroll_s2_helper(Idx{}, A, n, i, j, k, coef);
}

void simd_qr_unroll_vary(benchmark::State& state) {
    int n = state.range(0);
    //std::mt19937_64 gen(32);
    //std::normal_distribution<double> dist(0.0, 1.0);
     double* A = new double[n*n];
    // for (int i = 0; i < n*n; ++i)
    //     A[i] = dist(gen);
   
    for (int i = 0; i < n*n;i++) {
        A[i] = i*i + i;
    }
    for (int i = 0; i < n;i++) {
        for (int j = 0; j < n;j++) {
            std::swap(A[i * n + j], A[j * n + i]);
        }
    }
    constexpr std::size_t K = ;
    constexpr std::size_t size = std::experimental::native_simd<double>::size();
    
    using Type = std::experimental::native_simd<double>;
    for (auto _ : state) {
        for (int i = 1; i < n;i++) {
            for (int j = 0; j < i;j++) {
                std::experimental::native_simd<double> norm[K] = {};
                std::experimental::native_simd<double> in_pro[K] = {};
                for (int k = 0; k < n;k+=size*K) {
                    unroll<K>(norm, in_pro, A, n, i, j, k);
                    //Type va(&A[j * n + k], std::experimental::element_aligned);
                    //Type vb(&A[i * n + k], std::experimental::element_aligned);
                    //norm[0] += va * va;
                    //in_pro[0] += va * vb;
                }
                //std::cout << (std::experimental::reduce(in_pro[0])) << std::endl;
                for (int l = 1; l < K;l++) {
                    norm[0] += norm[l];
                    in_pro[0] += in_pro[l];
                }
                double coef = (std::experimental::reduce(in_pro[0]))
                 / (std::experimental::reduce(norm[0]));
                for (int k = 0; k < n; k +=size*K) {
                    unroll_s2<K>(A, n, i, j, k, coef);
                    // Type vj(&A[j * n + k], std::experimental::element_aligned);
                    // Type vi(&A[i * n + k], std::experimental::element_aligned);
                    // vi -= coef * vj;
                    // vi.copy_to(&A[i * n + k], std::experimental::element_aligned);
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
            //std::cout << pro << std::endl;
            if (abs(pro) > 1e-12) {
               //std::cout << pro << std::endl;
            }
        }
    }
    // for (int i = 0; i < n;i++) {
    //     for (int j = 0;j < n;j++) {
    //         printf("%0.3f ",A[i * n + j]);
    //     }
    //     printf("\n");
    // }
}

//BENCHMARK(naive_qr)->Arg(10)->Arg(100);
//BENCHMARK(reorder_qr)->Arg(10)->Arg(100);
BENCHMARK(simd_qr)->Arg(64);
//BENCHMARK(simd_qr_reduce_later)->Arg(10)->Arg(100);
//BENCHMARK(simd_qr_unroll)->Arg(24);
BENCHMARK(simd_qr_unroll_vary)->Arg(64);
BENCHMARK_MAIN();
