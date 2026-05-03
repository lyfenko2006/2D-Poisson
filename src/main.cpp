#include "inmost.h"
#include "global.hpp"
#include "Func_validation.hpp"
#include "Func_Poisson_2D.hpp"
#include <iostream>
#include <fstream>
#include <filesystem>

int main(int argc, char *argv[]){

    size_t N = 100;
    if (argc > 1){
        try{
            N = std::atoi(argv[1]);
        } catch (const std::exception& err) {
            std::cout << "Error reading argument. Using N = 100" << std::endl;
        }
    }

    double h = 1.0 / N;
    size_t N_inner = N - 1;
    size_t total_eqns = N_inner * N_inner;

    INMOST::Solver::Initialize(&argc, &argv);
    INMOST::Solver solver(INMOST::Solver::INNER_ILU2);

    solver.SetParameter("absolute_tolerance", "1e-14");
    solver.SetParameter("relative_tolerance", "1e-11");

    INMOST::Sparse::Matrix A_matrix;
    INMOST::Sparse::Vector RHS;
    INMOST::Sparse::Vector sol;

    A_matrix.SetInterval(0, total_eqns);
    RHS.SetInterval(0, total_eqns);
    sol.SetInterval(0, total_eqns);

    create_task(A_matrix, RHS, sol, N_inner, h);

    solver.SetMatrix(A_matrix);

    bool solved = solver.Solve(RHS, sol);
    std::cout << "num.iters: " << solver.Iterations() << std::endl;
    std::cout << "prec.time: " << solver.PreconditionerTime() << std::endl;
    std::cout << "iter.time: " << solver.IterationsTime() << std::endl;

    if (!solved){
        std::cout << "Linear solver failure!" << std::endl;
        std::cout << "Reason: " << solver.ReturnReason() << std::endl;
    } else {
        double cheb_err = error_Chebyshev(sol, N_inner, h);
        double euc_err = error_Euclidian(sol, N_inner, h);

        std::cout << "Error in the Euclidean norm: " << euc_err << std::endl;
        std::cout << "Error in the Chebyshev norm: " << cheb_err << std::endl;

        std::filesystem::path filepath = "result/result.csv";
        std::filesystem::create_directories(filepath.parent_path());
        std::ofstream outfile("result/result.csv", std::ios::app);
        if (outfile.is_open()) {
            outfile << N << "," << h << "," << cheb_err << "," << euc_err << "," 
                    << solver.PreconditionerTime() << "," << solver.IterationsTime() << "\n";
            outfile.close();
        } else {
            std::cout << "Couldn't open the results.csv file for writing!" << std::endl;
        }
    }
    
    INMOST::Solver::Finalize();
    return 0;
}