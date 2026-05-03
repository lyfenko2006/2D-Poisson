#ifndef FUNC_POISSON_2D_HPP
#define FUNC_POISSON_2D_HPP

#include "inmost.h"

void create_task(INMOST::Sparse::Matrix &A_matrix, INMOST::Sparse::Vector &RHS, 
        INMOST::Sparse::Vector &sol, size_t N_inner, double h);

#endif