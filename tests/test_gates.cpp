#include "../include/circuit.hpp"
#include <iostream>
#include <cassert>
#include <cmath>

// ------------------------------------------------------------
// tests/test_gates.cpp — Unit tests for core simulator
// Run these after any modification to verify correctness.
// ------------------------------------------------------------

using namespace qsim;

int passed = 0, failed = 0;

#define ASSERT_NEAR(a, b, tol, msg) \
    if (std::abs((a)-(b)) < (tol)) { ++passed; } \
    else { ++failed; std::cerr << "FAIL: " << msg << " (got " << (a) << " expected " << (b) << ")\n"; }

#define ASSERT_EQ(a, b, msg) \
    if ((a)==(b)) { ++passed; } \
    else { ++failed; std::cerr << "FAIL: " << msg << "\n"; }

// --- State vector tests ------------------------------------------

void test_initial_state() {
    QuantumState qs(3);
    ASSERT_NEAR(qs.probability(0), 1.0, EPS, "Initial state |000⟩ should have P=1");
    for (int i = 1; i < 8; ++i)
        ASSERT_NEAR(qs.probability(i), 0.0, EPS, "Non-zero prob in initial state");
}

void test_normalisation() {
    QuantumState qs(2);
    ASSERT_NEAR(qs.norm(), 1.0, EPS, "Norm should be 1");
}

// --- Gate tests --------------------------------------------------

void test_pauli_x() {
    QuantumState qs(1);
    apply_single_qubit_gate(qs, gate_X(), 0);
    ASSERT_NEAR(qs.probability(0), 0.0, EPS, "X: P(|0⟩) should be 0");
    ASSERT_NEAR(qs.probability(1), 1.0, EPS, "X: P(|1⟩) should be 1");
}

void test_hadamard() {
    QuantumState qs(1);
    apply_single_qubit_gate(qs, gate_H(), 0);
    ASSERT_NEAR(qs.probability(0), 0.5, EPS, "H: P(|0⟩)=0.5");
    ASSERT_NEAR(qs.probability(1), 0.5, EPS, "H: P(|1⟩)=0.5");
    // H applied twice should return to |0⟩
    apply_single_qubit_gate(qs, gate_H(), 0);
    ASSERT_NEAR(qs.probability(0), 1.0, EPS, "H^2 = I");
}

void test_pauli_z() {
    // Z|+⟩ = |−⟩: flips phase but not probabilities
    QuantumState qs(1);
    apply_single_qubit_gate(qs, gate_H(), 0);
    apply_single_qubit_gate(qs, gate_Z(), 0);
    ASSERT_NEAR(qs.probability(0), 0.5, EPS, "Z|+⟩: P(|0⟩)=0.5");
    ASSERT_NEAR(qs.probability(1), 0.5, EPS, "Z|+⟩: P(|1⟩)=0.5");
    // But amplitude of |1⟩ should be negative
    ASSERT_NEAR(qs[1].real(), -INV_SQRT2, EPS, "Z|+⟩: amplitude of |1⟩ = -1/sqrt(2)");
}

void test_x_x_identity() {
    // X·X = I
    QuantumState qs(1);
    apply_single_qubit_gate(qs, gate_X(), 0);
    apply_single_qubit_gate(qs, gate_X(), 0);
    ASSERT_NEAR(qs.probability(0), 1.0, EPS, "X·X = I");
}

// --- Two-qubit tests ---------------------------------------------

void test_cnot_bell() {
    // H on q0 then CNOT(0,1) → Bell state |Φ+⟩
    QuantumState qs(2);
    apply_single_qubit_gate(qs, gate_H(), 0);
    apply_cnot(qs, 0, 1);
    ASSERT_NEAR(qs.probability(0), 0.5, EPS, "Bell |Φ+⟩: P(|00⟩)=0.5");
    ASSERT_NEAR(qs.probability(3), 0.5, EPS, "Bell |Φ+⟩: P(|11⟩)=0.5");
    ASSERT_NEAR(qs.probability(1), 0.0, EPS, "Bell |Φ+⟩: P(|01⟩)=0");
    ASSERT_NEAR(qs.probability(2), 0.0, EPS, "Bell |Φ+⟩: P(|10⟩)=0");
}

void test_cnot_separable() {
    // CNOT with control |0⟩ should not change target
    QuantumState qs(2);   // |00⟩
    apply_cnot(qs, 0, 1);
    ASSERT_NEAR(qs.probability(0), 1.0, EPS, "CNOT|00⟩ = |00⟩");

    // CNOT with control |1⟩ should flip target
    QuantumState qs2(2);
    apply_single_qubit_gate(qs2, gate_X(), 0);  // → |10⟩
    apply_cnot(qs2, 0, 1);                       // → |11⟩
    ASSERT_NEAR(qs2.probability(3), 1.0, EPS, "CNOT|10⟩ = |11⟩");
}

// --- Circuit API tests -------------------------------------------

void test_circuit_api() {
    QuantumCircuit qc(2);
    qc.h(0).cx(0, 1);
    QuantumState s = qc.run();
    ASSERT_NEAR(s.probability(0), 0.5, EPS, "Circuit API Bell state: P(|00⟩)");
    ASSERT_NEAR(s.probability(3), 0.5, EPS, "Circuit API Bell state: P(|11⟩)");
}

void test_circuit_depth() {
    QuantumCircuit qc(2);
    qc.h(0).cx(0, 1).barrier().h(0);
    ASSERT_EQ(qc.depth(), 4, "Circuit depth = 4 (including barrier)");
}

// --- Rotation gate tests -----------------------------------------

void test_rx_pi() {
    // Rx(π)|0⟩ = -i|1⟩
    QuantumState qs(1);
    apply_single_qubit_gate(qs, gate_Rx(PI), 0);
    ASSERT_NEAR(qs.probability(1), 1.0, EPS, "Rx(π)|0⟩ → |1⟩");
}

void test_ry_pi() {
    QuantumState qs(1);
    apply_single_qubit_gate(qs, gate_Ry(PI), 0);
    ASSERT_NEAR(qs.probability(1), 1.0, EPS, "Ry(π)|0⟩ → |1⟩");
}

int main() {
    std::cout << "=== qsim-cpp Unit Tests ===\n\n";

    test_initial_state();
    test_normalisation();
    test_pauli_x();
    test_hadamard();
    test_pauli_z();
    test_x_x_identity();
    test_cnot_bell();
    test_cnot_separable();
    test_circuit_api();
    test_circuit_depth();
    test_rx_pi();
    test_ry_pi();

    std::cout << "\nResults: " << passed << " passed, " << failed << " failed\n";
    if (failed == 0) std::cout << "All tests passed.\n";

    return failed == 0 ? 0 : 1;
}
