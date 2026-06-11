#ifndef MATRIX_HPP
#define MATRIX_HPP

#include <vector>
#include <cassert>
#include <random>

class DenseMatrix {
private:
    std::size_t m_rows;
    std::size_t m_cols;
    std::vector<double> m_data;

public:
    DenseMatrix(std::size_t r, std::size_t c)
        : m_rows(r)
        , m_cols(c)
        , m_data(r * c, 0.0)
    {}

    double& operator()(std::size_t r, std::size_t c) {
        assert(r < m_rows && c < m_cols);
        return m_data[r * m_cols + c];
    }

    const double& operator()(std::size_t r, std::size_t c) const {
        assert(r < m_rows && c < m_cols);
        return m_data[r * m_cols + c];
    }

    double* data() { return m_data.data(); }
    const double* data() const { return m_data.data(); }
    
    std::size_t rows() const { return m_rows; }
    std::size_t cols() const { return m_cols; }
};

inline DenseMatrix createUniformMatrix(std::size_t N, double density) {
    DenseMatrix A(N, N);

    std::mt19937 gen(42);
    std::uniform_real_distribution<double> dist_val(1.0, 100.0);
    std::uniform_real_distribution<double> dist_prob(0.0, 1.0);

    for (std::size_t i = 0; i < N; i++) {
        for (std::size_t j = 0; j < N; j++) {
            if (dist_prob(gen) < density) {
                A(i, j) = dist_val(gen);
            }
        }
    }

    return A;
}

struct CSRMatrix {
    std::vector<double> val;
    std::vector<std::size_t> col_ind;
    std::vector<std::size_t> row_ptr;
};

#endif
