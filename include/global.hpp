#ifndef GLOBAL_HPP
#define GLOBAL_HPP

#include <cmath>

inline double u(double x, double y) { return sin(3 * x) * cos(4 * y); } 
inline double f(double x, double y) { return 25 * sin(3 * x) * cos(4 * y);}
inline size_t idx(size_t i, size_t j, size_t N_inner) { return (i-1) + (j-1) * N_inner; }

#endif