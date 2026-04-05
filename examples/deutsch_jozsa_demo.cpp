#include "../include/algorithms/deutsch_jozsa.hpp"
#include <iostream>

// ------------------------------------------------------------
// examples/deutsch_jozsa_demo.cpp
// ------------------------------------------------------------

int main() {
    using namespace qsim::algorithms;

    // Test all three oracle types
    run_deutsch_jozsa({ 3, FunctionType::CONSTANT_0, "f(x)=0 (constant)" });
    run_deutsch_jozsa({ 3, FunctionType::CONSTANT_1, "f(x)=1 (constant)" });
    run_deutsch_jozsa({ 3, FunctionType::BALANCED,   "f(x)=x0 (balanced)" });

    return 0;
}
