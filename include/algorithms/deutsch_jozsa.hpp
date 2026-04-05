#pragma once
#include "../circuit.hpp"
#include <functional>
#include <iostream>
#include <string>

// ------------------------------------------------------------
// algorithms/deutsch_jozsa.hpp
//
// Deutsch-Jozsa algorithm:
//   Given a black-box oracle f: {0,1}^n → {0,1}, determine
//   whether f is CONSTANT (same output for all inputs)
//   or BALANCED (0 for exactly half, 1 for the other half).
//
// Classical: requires 2^(n-1) + 1 queries in the worst case.
// Quantum:   requires exactly 1 query.
//
// Circuit structure (n-qubit input, 1 ancilla):
//   1. Initialise input qubits to |0⟩^n, ancilla to |1⟩
//   2. Apply H to all qubits
//   3. Apply oracle U_f
//   4. Apply H to input qubits
//   5. Measure input qubits: |0⟩^n → constant, else → balanced
// ------------------------------------------------------------

namespace qsim::algorithms {

enum class FunctionType { CONSTANT_0, CONSTANT_1, BALANCED };

// Represents an oracle as a phase kickback circuit.
// For teaching: we implement oracles for small n directly.
struct DeutschJozsaOracle {
    int n;                   // number of input qubits
    FunctionType type;
    std::string name;
};

// Apply the Deutsch-Jozsa oracle to the circuit.
// Input qubits: 0..n-1, ancilla: qubit n.
void apply_dj_oracle(QuantumCircuit& qc, const DeutschJozsaOracle& oracle) {
    int n = oracle.n;
    switch (oracle.type) {
        case FunctionType::CONSTANT_0:
            // f(x) = 0 for all x: oracle is identity (no-op)
            qc.barrier();
            break;

        case FunctionType::CONSTANT_1:
            // f(x) = 1 for all x: flip ancilla unconditionally
            qc.x(n);   // flip ancilla
            qc.barrier();
            qc.x(n);   // flip back (net: phase kickback -1 on ancilla)
            // Simpler: just apply X to ancilla (U_f |x⟩|y⟩ = |x⟩|y⊕1⟩)
            break;

        case FunctionType::BALANCED:
            // f(x) = x_0 (first bit): CNOT from q[0] to ancilla
            qc.barrier();
            qc.cx(0, n);
            qc.barrier();
            break;
    }
}

// Run the full Deutsch-Jozsa algorithm and print result
void run_deutsch_jozsa(const DeutschJozsaOracle& oracle) {
    int total = oracle.n + 1;  // n input + 1 ancilla
    QuantumCircuit qc(total);

    std::cout << "=== Deutsch-Jozsa Algorithm ===\n";
    std::cout << "n=" << oracle.n << " input qubits, oracle: " << oracle.name << "\n\n";

    // Step 1: Prepare ancilla in |1⟩
    qc.x(oracle.n);

    // Step 2: Hadamard on all qubits
    for (int i = 0; i < total; ++i) qc.h(i);

    // Step 3: Oracle
    apply_dj_oracle(qc, oracle);

    // Step 4: Hadamard on input qubits
    for (int i = 0; i < oracle.n; ++i) qc.h(i);

    // Step 5: Run
    qc.print_diagram();
    QuantumState result = qc.run();

    std::cout << "Final state:\n";
    result.print();

    // Interpret: probability of measuring |0⟩^n on input qubits
    // After D-J, constant → all amplitude in |0...0X⟩, balanced → no amplitude there
    double p_all_zero = 0;
    int ancilla_mask = 1;  // ancilla is qubit n (LSB in our convention)
    for (int i = 0; i < result.dim(); ++i) {
        // Check if input qubits are all |0⟩ (top n bits = 0)
        int input_bits = i >> 1;   // shift out ancilla
        if (input_bits == 0)
            p_all_zero += result.probability(i);
    }

    std::cout << "\nP(input = |0...0⟩) = " << std::fixed
              << std::setprecision(4) << p_all_zero << "\n";
    std::cout << "Verdict: f is " 
              << (p_all_zero > 0.5 ? "CONSTANT" : "BALANCED") << "\n\n";
}

} // namespace qsim::algorithms
