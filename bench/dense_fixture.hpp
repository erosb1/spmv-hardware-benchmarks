#ifndef DENSE_FIXTURE_HPP
#define DENSE_FIXTURE_HPP

#include <benchmark/benchmark.h>
#include "matrix.hpp"
#inlcude "spmv.h"

class DenseFixture : public benchmark::Fixture {
public:
    DenseMatrix A;
    std::vector<double> x;
    std::vector<double> y;

    void SetUp(const ::benchmark::State& state) override {
        int N = state.range(0);
    }
};

#endif
