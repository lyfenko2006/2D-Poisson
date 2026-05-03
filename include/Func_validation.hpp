#ifndef FUNC_VALIDATION_HPP
#define FUNC_VALIDATION_HPP

#include "inmost.h"

double error_Chebyshev(INMOST::Sparse::Vector &sol, size_t N_inner, double h);
double error_Euclidian(INMOST::Sparse::Vector &sol, size_t N_inner, double h);

#endif