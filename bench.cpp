#include <benchmark/benchmark.h>
#include <vector>
#include <experimental/simd>
#include <algorithm>
#include <numeric>
#include <memory_resource>

static void pmr_simd(benchmark::State& state) {
    using Type = std::experimental::parallelism_v2::fixed_size_simd<double, 2>;
    int n = state.range(0);
    std::pmr::monotonic_buffer_resource pool1(sizeof(double)* state.range(0));
    std::pmr::monotonic_buffer_resource pool2(sizeof(double)* state.range(0));
    std::pmr::vector<double> a(&pool1);
    std::pmr::vector<double> b(&pool2);
    a.assign(n, 1);
    b.assign(n, 1);
    for (auto _ : state) {
        Type sum = 0.0;
        for (int i = 0; i < state.range(0);i += 2) {
            Type va(&a[i], std::experimental::parallelism_v2::element_aligned);
            Type vb(&b[i], std::experimental::parallelism_v2::element_aligned);
            sum += va * vb;
        }
        double res = std::experimental::parallelism_v2::reduce(sum);
    }
}

// g++-15 -std=c++20 -O3 -march=native -Ibenchmark/include -Lbenchmark/build/src -lbenchmark -lpthread bench.cpp -o my_bench
static void BM_simd(benchmark::State& state) {
    for (auto _ : state) {
        std::experimental::fixed_size_simd<double, 2> a;
        a = 1;
        for (int i = 0; i < state.range(0); ++i) {
            double f = std::experimental::parallelism_v2::reduce(a, std::plus<>());  
        }

    }
}

static void innerproduct(benchmark::State& state) {
    using Type = std::experimental::parallelism_v2::fixed_size_simd<double, 2>;
    std::size_t n = state.range(0);
    std::vector<double> a;
    std::vector<double> b;
    a.assign(n, 1);
    b.assign(n, 1);
    for (auto _ : state) {
        Type sum = 0.0;
        for (int i = 0; i < n; i+= 2) {
            Type va(&a[i], std::experimental::parallelism_v2::element_aligned);
            Type vb(&b[i], std::experimental::parallelism_v2::element_aligned);
            sum += va * vb;
        }
        double res = std::experimental::parallelism_v2::reduce(sum);

    }
}

static void innerproduct_reg(benchmark::State& state) {
    std::size_t n = state.range(0);
    std::vector<double> a;
    std::vector<double> b;
    a.assign(n, 1);
    b.assign(n, 1);
    for (auto _ : state) {
        double sum = 0.0;
        for (int i = 0; i < n; i++) {
            sum += a[i] * b[i];
        }

    }
}

static void BM_Vec(benchmark::State& state) {
    std::vector<double> a;
    a.assign(10, 1);
    std::experimental::parallelism_v2::__m128d x = {1.0, 2.0};
    for (auto _ : state) {
        for (int i = 0; i < state.range(0); ++i) {
            double _ = std::reduce(a.begin(), a.end(), 0.f);
        }

    }
}

BENCHMARK(innerproduct)->Arg(1000000);
BENCHMARK(innerproduct_reg)->Arg(1000000);
BENCHMARK(pmr_simd)->Arg(1000000);


BENCHMARK_MAIN();
