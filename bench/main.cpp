#include <Eigen/Core>
#include <benchmark/benchmark.h>
#include <vector>
#include <random>
#include <Eigen/Sparse>
#include "spmv.h"

class SpMVFixture : public benchmark::Fixture {
public:
    std::size_t N = 1000;
    double density = 0.01;

    DenseMatrix dense_A{N, N};

    CSRMatrix csr_A;
    std::vector<double> x;
    std::vector<double> y;

    void SetUp(const ::benchmark::State& state) override {
        x.resize(N);
        y.resize(N, 0.0);

        std::mt19937 gen(42);
        std::uniform_real_distribution<double> dist_val(1.0, 100.0);
        std::uniform_real_distribution<double> dist_prob(1.0, 100.0);

        for (std::size_t i = 0; i < N; i++) {
            for (std::size_t j = 0; j < N; j++) {
                if (dist_prob(gen) < density) {
                    dense_A(i, j) = dist_val(gen);
                }
            }
        }

        for (std::size_t i = 0; i < N; i++) {
            x[i] = dist_val(gen);
        }

        csr_A = convert_to_csr(dense_A);
    }

    void TearDown(const ::benchmark::State& state) override {
        // RAII handles this
    }
};


BENCHMARK_F(SpMVFixture, BM_DenseSpMV)(benchmark::State& state) {
    for (auto _ : state) {
        spmv_dense(dense_A, x, y);

        benchmark::DoNotOptimize(y.data());
    }
}


BENCHMARK_F(SpMVFixture, BM_CSRSpMV)(benchmark::State& state) {
    for (auto _ : state) {
        spmv_csr(csr_A, x, y);

        benchmark::DoNotOptimize(y.data());
    }
}

BENCHMARK_MAIN();
