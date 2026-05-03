#include "inmost.h"
#include "global.hpp"

void create_task(INMOST::Sparse::Matrix &A_matrix, INMOST::Sparse::Vector &RHS, 
        INMOST::Sparse::Vector &sol, size_t N_inner, double h) {
            for (size_t j = 1; j <= N_inner; j++){
        for (size_t i = 1; i <= N_inner; i++){
            double x = i * h;
            double y = j * h;
            size_t index = idx(i, j, N_inner);

            A_matrix[index][index] = 4.0;
            RHS[index] = f(x, y) * h * h;

            if (i > 1) {
                A_matrix[index][idx(i - 1, j, N_inner)] = -1.0;
            } else {
                RHS[index] += u(0.0, y);
            }

            if (i < N_inner) {
                A_matrix[index][idx(i + 1, j, N_inner)] = -1.0;
            } else {
                RHS[index] += u(1.0, y);
            }

            if (j > 1) {
                A_matrix[index][idx(i, j - 1, N_inner)] = -1.0;
            } else {
                RHS[index] += u(x, 0.0);
            }

            if (j < N_inner) {
                A_matrix[index][idx(i, j + 1, N_inner)] = -1.0;
            } else {
                RHS[index] += u(x, 1.0);
            }

        }
    }
}