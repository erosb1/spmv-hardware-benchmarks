#ifndef SPARSE_OPS
#define SPARSE_OPS

#include <vector>
#include <cassert>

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

struct CSRMatrix {
    std::vector<double> val;
    std::vector<std::size_t> col_ind;
    std::vector<std::size_t> row_ptr;
};

void spmv_dense(const DenseMatrix& A, const std::vector<double>& x, std::vector<double>& y);
CSRMatrix convert_to_csr(const DenseMatrix& A);
void spmv_csr(const CSRMatrix& A, const std::vector<double>& x, std::vector<double>& y);

#endif
