#pragma once
#include "types.hpp"
#include "state_vector.hpp"
#include <functional>

// ------------------------------------------------------------
// gate.hpp
//
// Quantum gates are represented as unitary matrices.
// Single-qubit gates: 2x2 matrices.
// Two-qubit gates:    4x4 matrices.
//
// Application uses tensor product expansion:
//   For an n-qubit state, a single-qubit gate G on qubit q is
//   applied as I⊗...⊗G⊗...⊗I (G in position q).
// ------------------------------------------------------------

namespace qsim {

// ---- 2x2 matrix utilities -------------------------------------------

// Multiply two 2x2 matrices
inline Matrix mat2_mul(const Matrix& A, const Matrix& B) {
    Matrix C(2, std::vector<Complex>(2, 0));
    for (int i = 0; i < 2; ++i)
        for (int j = 0; j < 2; ++j)
            for (int k = 0; k < 2; ++k)
                C[i][j] += A[i][k] * B[k][j];
    return C;
}

// ---- Single-qubit gate definitions ----------------------------------

// Identity
inline Matrix gate_I() {
    return { {1, 0}, {0, 1} };
}

// Pauli-X (NOT)
inline Matrix gate_X() {
    return { {0, 1}, {1, 0} };
}

// Pauli-Y
inline Matrix gate_Y() {
    using namespace std::complex_literals;
    return { {0, -1i}, {1i, 0} };
}

// Pauli-Z
inline Matrix gate_Z() {
    return { {1, 0}, {0, -1} };
}

// Hadamard
inline Matrix gate_H() {
    return {
        { Complex(INV_SQRT2), Complex(INV_SQRT2) },
        { Complex(INV_SQRT2), Complex(-INV_SQRT2) }
    };
}

// S gate (phase pi/2)
inline Matrix gate_S() {
    return { {1, 0}, {0, Complex(0,1)} };
}

// S† (adjoint)
inline Matrix gate_Sdg() {
    return { {1, 0}, {0, Complex(0,-1)} };
}

// T gate (phase pi/4)
inline Matrix gate_T() {
    return { {1, 0}, {0, Complex(INV_SQRT2, INV_SQRT2)} };
}

// T† (adjoint)
inline Matrix gate_Tdg() {
    return { {1, 0}, {0, Complex(INV_SQRT2, -INV_SQRT2)} };
}

// General phase gate R(phi): |0⟩→|0⟩, |1⟩→e^{i phi}|1⟩
inline Matrix gate_P(double phi) {
    return { {1, 0}, {0, std::exp(Complex(0, phi))} };
}

// Rx(theta): rotation around X-axis by theta
inline Matrix gate_Rx(double theta) {
    double c = std::cos(theta / 2), s = std::sin(theta / 2);
    return { {Complex(c,0), Complex(0,-s)},
             {Complex(0,-s), Complex(c,0)} };
}

// Ry(theta): rotation around Y-axis by theta
inline Matrix gate_Ry(double theta) {
    double c = std::cos(theta / 2), s = std::sin(theta / 2);
    return { {Complex(c,0), Complex(-s,0)},
             {Complex(s,0), Complex(c,0)} };
}

// Rz(theta): rotation around Z-axis by theta
inline Matrix gate_Rz(double theta) {
    return { {std::exp(Complex(0,-theta/2)), 0},
             {0, std::exp(Complex(0, theta/2))} };
}


// ---- Gate application to QuantumState -------------------------------

// Apply a 2x2 gate matrix to qubit `target` of state `qs`.
// Iterates over all pairs of basis states that differ only in bit `target`.
void apply_single_qubit_gate(QuantumState& qs, const Matrix& gate, int target) {
    int n   = qs.num_qubits();
    int dim = qs.dim();

    if (target < 0 || target >= n)
        throw std::out_of_range("Target qubit index out of range");

    // bit position in integer index (qubit 0 = most significant = bit n-1)
    int bit = n - 1 - target;

    for (int i = 0; i < dim; ++i) {
        if ((i >> bit) & 1) continue;   // process each |0⟩ partner once
        int j = i | (1 << bit);         // |1⟩ partner

        Complex a0 = qs[i], a1 = qs[j];
        qs[i] = gate[0][0] * a0 + gate[0][1] * a1;
        qs[j] = gate[1][0] * a0 + gate[1][1] * a1;
    }
}

// Apply CNOT: control qubit `ctrl`, target qubit `tgt`.
void apply_cnot(QuantumState& qs, int ctrl, int tgt) {
    int n   = qs.num_qubits();
    int dim = qs.dim();

    if (ctrl < 0 || ctrl >= n || tgt < 0 || tgt >= n || ctrl == tgt)
        throw std::invalid_argument("Invalid CNOT qubit indices");

    int ctrl_bit = n - 1 - ctrl;
    int tgt_bit  = n - 1 - tgt;

    for (int i = 0; i < dim; ++i) {
        // Only flip target when control is |1⟩ and target is |0⟩
        if (!((i >> ctrl_bit) & 1)) continue;
        if ((i >> tgt_bit) & 1) continue;
        int j = i | (1 << tgt_bit);          // flip target bit
        std::swap(qs[i], qs[j]);
    }
}

// Apply CZ (controlled-Z): control `ctrl`, target `tgt`.
void apply_cz(QuantumState& qs, int ctrl, int tgt) {
    int n        = qs.num_qubits();
    int ctrl_bit = n - 1 - ctrl;
    int tgt_bit  = n - 1 - tgt;

    for (int i = 0; i < qs.dim(); ++i) {
        if (((i >> ctrl_bit) & 1) && ((i >> tgt_bit) & 1))
            qs[i] = -qs[i];
    }
}

// Apply SWAP
void apply_swap(QuantumState& qs, int q1, int q2) {
    apply_cnot(qs, q1, q2);
    apply_cnot(qs, q2, q1);
    apply_cnot(qs, q1, q2);
}

// Apply Toffoli (CCX): two controls, one target
void apply_toffoli(QuantumState& qs, int ctrl1, int ctrl2, int tgt) {
    int n     = qs.num_qubits();
    int b1    = n - 1 - ctrl1;
    int b2    = n - 1 - ctrl2;
    int bt    = n - 1 - tgt;

    for (int i = 0; i < qs.dim(); ++i) {
        if (!((i >> b1) & 1) || !((i >> b2) & 1)) continue;
        if ((i >> bt) & 1) continue;
        int j = i | (1 << bt);
        std::swap(qs[i], qs[j]);
    }
}

} // namespace qsim
