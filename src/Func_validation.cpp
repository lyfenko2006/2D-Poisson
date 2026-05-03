#include "inmost.h"
#include <cmath>
#include "global.hpp"

double error_Chebyshev(INMOST::Sparse::Vector &sol, size_t N_inner, double h) {
    double max_err = 0.0;
    
    for (size_t j = 1; j <= N_inner; j++){
        for (size_t i = 1; i <= N_inner; i++){
            size_t index = idx(i, j, N_inner);
            double x = i * h;
            double y = j * h;
            
            double err = std::abs(sol[index] - u(x,y));
            if (err > max_err) {
                max_err = err;
            }
        }
    }
    return max_err;
}

double error_Euclidian(INMOST::Sparse::Vector &sol, size_t N_inner, double h) {
    double err = 0.0;
    
    for (size_t j = 1; j <= N_inner; j++){
        for (size_t i = 1; i <= N_inner; i++){
            size_t index = idx(i, j, N_inner);
            double x = i * h;
            double y = j * h;
            
            double diff = sol[index] - u(x, y);
            err += diff * diff;
        }
    }
    return std::sqrt(err * h * h);
}