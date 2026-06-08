#include "spmv.h"
#include <cassert>

void spmv_dense(const DenseMatrix& A, const std::vector<double>& x, std::vector<double>& y) {
    assert(A.cols() == x.size());
    assert(A.rows() == y.size());

    for (std::size_t i = 0; i < A.rows(); i++) {
        double sum = 0.0;
        for (std::size_t j = 0; j < A.cols(); j++) {
            sum += A(i, j) * x[j];
        }
        y[i] = sum;
    }
}

CSRMatrix convert_to_csr(const DenseMatrix& A) {
    std::vector<double> val;
    std::vector<std::size_t> col_ind;
    std::vector<std::size_t> row_ptr(A.rows() + 1, 0);

    std::size_t nonzero_count = 0;

    for (std::size_t i = 0; i < A.rows(); i++) {
        row_ptr[i] = nonzero_count;
        for (std::size_t j = 0; j < A.cols(); j++) {
            if (A(i,j) != 0.0) {
                val.emplace_back(A(i, j));
                col_ind.emplace_back(j);
                nonzero_count++;
            }
        }
    }

    row_ptr[A.rows()] = nonzero_count;

    return CSRMatrix{val, col_ind, row_ptr};
}

void spmv_csr(const CSRMatrix& A, const std::vector<double>& x, std::vector<double>& y) {
    assert(A.row_ptr.size() == y.size() + 1);
    assert(A.val.size() == A.row_ptr.back());
    assert(A.col_ind.size() == A.row_ptr.back());

    for (std::size_t i = 0; i < y.size(); i++) {
        double sum = 0.0;
        
        std::size_t row_start = A.row_ptr[i];
        std::size_t row_end   = A.row_ptr[i + 1];

        for (std::size_t k = row_start; k < row_end; k++) {
            std::size_t j = A.col_ind[k];
            sum += A.val[k] * x[j];
        }
        y[i] = sum;
    }
}




