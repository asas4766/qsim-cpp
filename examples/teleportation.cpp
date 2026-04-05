#include "../include/circuit.hpp"
#include <iostream>
#include <iomanip>

// ------------------------------------------------------------
// examples/teleportation.cpp
//
// Quantum teleportation: transfer qubit state from Alice to Bob
// using one Bell pair and two classical bits.
//
// Qubits:
//   q[0] = Alice's message qubit (state to teleport)
//   q[1] = Alice's half of Bell pair
//   q[2] = Bob's half of Bell pair
// ------------------------------------------------------------

using namespace qsim;

void teleport(double theta, double phi) {
    // theta, phi parameterise the state to teleport:
    //   |ψ⟩ = cos(θ/2)|0⟩ + e^{iφ}sin(θ/2)|1⟩

    std::cout << "Teleporting |ψ⟩ = cos(" << std::setprecision(3)
              << theta/2 << ")|0⟩ + e^{i" << phi << "}sin(" << theta/2 << ")|1⟩\n";

    QuantumCircuit qc(3);

    // --- Prepare Alice's qubit in state |ψ⟩ ---
    qc.ry(0, theta);
    qc.p(0, phi);

    qc.barrier();

    // --- Prepare Bell pair between q[1] and q[2] ---
    qc.h(1).cx(1, 2);

    qc.barrier();

    // --- Alice's operations ---
    qc.cx(0, 1);     // CNOT: message → Alice's Bell qubit
    qc.h(0);         // Hadamard on message qubit

    qc.barrier();

    // Run circuit to get state before measurement
    QuantumState qs = qc.run();

    // --- Measure q[0] and q[1] (Alice's classical bits) ---
    int m0 = qs.measure_qubit(0);
    int m1 = qs.measure_qubit(1);

    std::cout << "Alice's measurement: m0=" << m0 << " m1=" << m1 << "\n";

    // --- Bob applies corrections based on classical bits ---
    if (m1 == 1) apply_single_qubit_gate(qs, gate_X(), 2);  // X correction
    if (m0 == 1) apply_single_qubit_gate(qs, gate_Z(), 2);  // Z correction

    // Verify: Bob's qubit should be in |ψ⟩
    // Compute expected amplitudes
    double expected_r = std::cos(theta / 2);
    double expected_i_r = std::sin(theta / 2) * std::cos(phi);
    double expected_i_i = std::sin(theta / 2) * std::sin(phi);

    // Bob's qubit is qubit 2; read off amplitudes from the collapsed state
    // After collapsing qubits 0 and 1, only Bob's qubit remains meaningful
    std::cout << "Bob's qubit state:\n";
    qs.print(true);

    std::cout << "Expected: (" << std::setprecision(4) << expected_r << ", 0)  |0⟩\n";
    std::cout << "          (" << expected_i_r << " + " << expected_i_i << "i) |1⟩\n\n";
}

int main() {
    std::cout << "=== Quantum Teleportation ===\n\n";

    teleport(PI / 3, PI / 4);    // arbitrary state
    teleport(PI / 2, 0);         // |+⟩ state
    teleport(PI,     0);         // |1⟩ state

    return 0;
}
