#pragma once
#include "../circuit.hpp"
#include <algorithm>
#include <cmath>
#include <iostream>
#include <vector>
#include <iomanip>

// ------------------------------------------------------------
// algorithms/grover.hpp
//
// Grover's algorithm — unstructured search.
//
// Problem: find a marked element w in a database of N=2^n items.
// Classical: O(N) queries.
// Quantum:   O(sqrt(N)) queries.
//
// Circuit structure:
//   1. Hadamard all n qubits → uniform superposition
//   2. Repeat ~pi/4 * sqrt(N) times:
//        a. Oracle  U_w: flips phase of |w⟩
//        b. Diffuser D:  inversion about average (2|ψ⟩⟨ψ| - I)
//   3. Measure → finds |w⟩ with high probability
// ------------------------------------------------------------

namespace qsim::algorithms {

// Apply phase oracle for target state `target`:
//   U_w |x⟩ = -|x⟩ if x == target, else |x⟩
// Implementation: flip all qubits to make target = |1...1⟩,
//                 apply multi-controlled-Z (via Toffoli decomposition),
//                 then flip back.
void apply_grover_oracle(QuantumState& qs, int target, int n) {
    // Direct approach: negate amplitude of target basis state
    qs[target] = -qs[target];
}

// Apply Grover diffuser: 2|ψ⟩⟨ψ| - I
// where |ψ⟩ = H^n|0...0⟩ is the uniform superposition.
// Equivalent to: H^n → phase-flip all states except |0⟩ → H^n
void apply_diffuser(QuantumState& qs, int n) {
    // Step 1: H^n
    QuantumCircuit h_circuit(n);
    for (int i = 0; i < n; ++i) h_circuit.h(i);
    // Apply H manually using the circuit execute helper
    for (int q = 0; q < n; ++q)
        apply_single_qubit_gate(qs, gate_H(), q);

    // Step 2: Phase flip everything except |0⟩
    //         i.e. qs[i] = -qs[i] for i != 0
    for (int i = 1; i < qs.dim(); ++i)
        qs[i] = -qs[i];

    // Step 3: H^n again
    for (int q = 0; q < n; ++q)
        apply_single_qubit_gate(qs, gate_H(), q);
}

// Run Grover's algorithm
// n         = number of qubits (searches 2^n items)
// target    = index of the marked element
// verbose   = print state after each iteration
void run_grover(int n, int target, bool verbose = false) {
    int N = 1 << n;
    int iterations = (int)std::round(PI / 4.0 * std::sqrt((double)N));
    if (iterations < 1) iterations = 1;

    std::cout << "=== Grover's Search Algorithm ===\n";
    std::cout << "n=" << n << " qubits, N=" << N << " items\n";
    std::cout << "Target: |" << target << "⟩ (binary: ";
    for (int b = n-1; b >= 0; --b) std::cout << ((target >> b) & 1);
    std::cout << ")\n";
    std::cout << "Optimal iterations: " << iterations << "\n\n";

    // Initialise
    QuantumState qs(n);
    // Apply H to all qubits → uniform superposition
    for (int q = 0; q < n; ++q)
        apply_single_qubit_gate(qs, gate_H(), q);

    if (verbose) {
        std::cout << "After initialisation (uniform superposition):\n";
        qs.print();
    }

    // Grover iterations
    for (int iter = 1; iter <= iterations; ++iter) {
        // Oracle
        apply_grover_oracle(qs, target, n);
        // Diffuser
        apply_diffuser(qs, n);

        if (verbose) {
            std::cout << "After iteration " << iter << ":\n";
            std::cout << "  P(target) = " << std::fixed << std::setprecision(4)
                      << qs.probability(target) << "\n";
        }
    }

    // Print probability distribution
    std::cout << "\nFinal probability distribution:\n";
    auto probs = qs.probabilities();
    // Print top 5 by probability
    std::vector<std::pair<double,int>> sorted;
    for (int i = 0; i < N; ++i) sorted.push_back({probs[i], i});
    std::sort(sorted.rbegin(), sorted.rend());

    std::cout << std::fixed << std::setprecision(4);
    int show = std::min(5, N);
    for (int k = 0; k < show; ++k) {
        auto [p, idx] = sorted[k];
        std::cout << "  |";
        for (int b = n-1; b >= 0; --b) std::cout << ((idx >> b) & 1);
        std::cout << "⟩ (idx=" << idx << ")  p=" << p;
        if (idx == target) std::cout << "  ← TARGET";
        std::cout << "\n";
    }

    // Measure
    int measured = qs.measure();
    std::cout << "\nMeasurement outcome: |" << measured << "⟩\n";
    std::cout << (measured == target ? "SUCCESS: found the target!" : "FAILED (try again)") << "\n\n";
}

// Sweep: run Grover for a range of n values, report success probability
void grover_scaling_study(int n_min = 2, int n_max = 8) {
    std::cout << "=== Grover Scaling Study ===\n";
    std::cout << std::setw(6) << "n" << std::setw(10) << "N=2^n"
              << std::setw(12) << "iterations" << std::setw(16) << "P(success)\n";
    std::cout << std::string(44, '-') << "\n";

    for (int n = n_min; n <= n_max; ++n) {
        int N = 1 << n;
        int iters = (int)std::round(PI / 4.0 * std::sqrt((double)N));
        if (iters < 1) iters = 1;
        int target = N / 3;  // arbitrary target

        QuantumState qs(n);
        for (int q = 0; q < n; ++q) apply_single_qubit_gate(qs, gate_H(), q);
        for (int i = 0; i < iters; ++i) {
            apply_grover_oracle(qs, target, n);
            apply_diffuser(qs, n);
        }

        double p_success = qs.probability(target);
        std::cout << std::setw(6) << n
                  << std::setw(10) << N
                  << std::setw(12) << iters
                  << std::setw(16) << std::fixed << std::setprecision(4) << p_success << "\n";
    }
    std::cout << "\n";
}

} // namespace qsim::algorithms
