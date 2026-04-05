#include "../include/algorithms/grover.hpp"
#include <iostream>

// ------------------------------------------------------------
// examples/grover_demo.cpp
// Runs Grover's search and a scaling study.
// ------------------------------------------------------------

int main() {
    // Simple 3-qubit search (8 items, target = 5)
    qsim::algorithms::run_grover(3, 5, /*verbose=*/true);

    // Slightly larger search
    qsim::algorithms::run_grover(4, 11, /*verbose=*/false);

    // Scaling study: show quadratic speedup
    qsim::algorithms::grover_scaling_study(2, 8);

    return 0;
}
