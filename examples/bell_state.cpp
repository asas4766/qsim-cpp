#include "../include/circuit.hpp"
#include <iostream>

// ------------------------------------------------------------
// examples/bell_state.cpp
//
// Demonstrates entanglement by creating all four Bell states:
//   |Φ+⟩ = (|00⟩ + |11⟩) / sqrt(2)
//   |Φ-⟩ = (|00⟩ - |11⟩) / sqrt(2)
//   |Ψ+⟩ = (|01⟩ + |10⟩) / sqrt(2)
//   |Ψ-⟩ = (|01⟩ - |10⟩) / sqrt(2)
// ------------------------------------------------------------

using namespace qsim;

QuantumState bell_phi_plus() {
    QuantumCircuit qc(2);
    qc.h(0).cx(0, 1);
    return qc.run();
}

QuantumState bell_phi_minus() {
    QuantumCircuit qc(2);
    qc.h(0).z(0).cx(0, 1);
    return qc.run();
}

QuantumState bell_psi_plus() {
    QuantumCircuit qc(2);
    qc.h(0).cx(0, 1).x(1);
    return qc.run();
}

QuantumState bell_psi_minus() {
    QuantumCircuit qc(2);
    qc.h(0).z(0).cx(0, 1).x(1);
    return qc.run();
}

int main() {
    std::cout << "=== Bell States ===\n\n";

    std::cout << "|Φ+⟩ = (|00⟩ + |11⟩)/√2\n";
    bell_phi_plus().print();

    std::cout << "\n|Φ-⟩ = (|00⟩ - |11⟩)/√2\n";
    bell_phi_minus().print();

    std::cout << "\n|Ψ+⟩ = (|01⟩ + |10⟩)/√2\n";
    bell_psi_plus().print();

    std::cout << "\n|Ψ-⟩ = (|01⟩ - |10⟩)/√2\n";
    bell_psi_minus().print();

    std::cout << "\n--- Measurement demonstration ---\n";
    std::cout << "Measuring |Φ+⟩ 10 times (should see only 00 or 11):\n";
    for (int i = 0; i < 10; ++i) {
        QuantumState s = bell_phi_plus();
        int r = s.measure();
        std::cout << "  " << (r == 0 ? "|00⟩" : (r == 3 ? "|11⟩" : "???")) << "\n";
    }

    return 0;
}
