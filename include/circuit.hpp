#pragma once
#include "types.hpp"
#include "state_vector.hpp"
#include "gate.hpp"
#include <vector>
#include <string>
#include <functional>
#include <iostream>
#include <iomanip>

// ------------------------------------------------------------
// circuit.hpp
//
// QuantumCircuit is the primary API class.
// Usage:
//   QuantumCircuit qc(2);        // 2-qubit circuit
//   qc.h(0);                     // Hadamard on qubit 0
//   qc.cx(0, 1);                 // CNOT: ctrl=0, tgt=1
//   auto result = qc.run();      // returns final QuantumState
//   result.print();
// ------------------------------------------------------------

namespace qsim {

// A single instruction stored in the circuit
struct Instruction {
    enum class Type {
        H, X, Y, Z, S, Sdg, T, Tdg,
        P, Rx, Ry, Rz,
        CX, CZ, SWAP, Toffoli,
        Barrier                   // visual separator (no-op)
    };

    Type        type;
    std::vector<int> qubits;      // affected qubits
    double      angle = 0.0;      // for parameterised gates
    std::string label;            // human-readable name
};

class QuantumCircuit {
public:
    explicit QuantumCircuit(int num_qubits)
        : n_(num_qubits)
    {
        if (num_qubits < 1)
            throw std::invalid_argument("Need at least 1 qubit");
    }

    int num_qubits() const { return n_; }

    // ---- Single-qubit gates -----------------------------------------
    QuantumCircuit& h(int q)             { add({Instruction::Type::H,   {q}, 0, "H"}); return *this; }
    QuantumCircuit& x(int q)             { add({Instruction::Type::X,   {q}, 0, "X"}); return *this; }
    QuantumCircuit& y(int q)             { add({Instruction::Type::Y,   {q}, 0, "Y"}); return *this; }
    QuantumCircuit& z(int q)             { add({Instruction::Type::Z,   {q}, 0, "Z"}); return *this; }
    QuantumCircuit& s(int q)             { add({Instruction::Type::S,   {q}, 0, "S"}); return *this; }
    QuantumCircuit& sdg(int q)           { add({Instruction::Type::Sdg, {q}, 0, "S†"}); return *this; }
    QuantumCircuit& t(int q)             { add({Instruction::Type::T,   {q}, 0, "T"}); return *this; }
    QuantumCircuit& tdg(int q)           { add({Instruction::Type::Tdg, {q}, 0, "T†"}); return *this; }
    QuantumCircuit& p(int q, double phi) { add({Instruction::Type::P,   {q}, phi, "P(" + fmt(phi) + ")"}); return *this; }
    QuantumCircuit& rx(int q, double a)  { add({Instruction::Type::Rx,  {q}, a,   "Rx"}); return *this; }
    QuantumCircuit& ry(int q, double a)  { add({Instruction::Type::Ry,  {q}, a,   "Ry"}); return *this; }
    QuantumCircuit& rz(int q, double a)  { add({Instruction::Type::Rz,  {q}, a,   "Rz"}); return *this; }

    // ---- Two-qubit gates --------------------------------------------
    QuantumCircuit& cx(int ctrl, int tgt)  { add({Instruction::Type::CX,   {ctrl, tgt}, 0, "CX"});  return *this; }
    QuantumCircuit& cz(int ctrl, int tgt)  { add({Instruction::Type::CZ,   {ctrl, tgt}, 0, "CZ"});  return *this; }
    QuantumCircuit& swap(int q1, int q2)   { add({Instruction::Type::SWAP, {q1, q2},    0, "SWAP"}); return *this; }

    // ---- Three-qubit gate -------------------------------------------
    QuantumCircuit& ccx(int c1, int c2, int tgt) {
        add({Instruction::Type::Toffoli, {c1, c2, tgt}, 0, "CCX"});
        return *this;
    }

    // ---- Visual hint ------------------------------------------------
    QuantumCircuit& barrier() { add({Instruction::Type::Barrier, {}, 0, "---"}); return *this; }

    // ---- Circuit execution ------------------------------------------

    // Execute and return the final quantum state
    QuantumState run() const {
        QuantumState qs(n_);
        for (const auto& instr : instructions_)
            execute_instruction(qs, instr);
        return qs;
    }

    // Execute a single instruction on a given state (in-place)
    static void execute_instruction(QuantumState& qs, const Instruction& instr) {
        using T = Instruction::Type;
        switch (instr.type) {
            case T::H:       apply_single_qubit_gate(qs, gate_H(),  instr.qubits[0]); break;
            case T::X:       apply_single_qubit_gate(qs, gate_X(),  instr.qubits[0]); break;
            case T::Y:       apply_single_qubit_gate(qs, gate_Y(),  instr.qubits[0]); break;
            case T::Z:       apply_single_qubit_gate(qs, gate_Z(),  instr.qubits[0]); break;
            case T::S:       apply_single_qubit_gate(qs, gate_S(),  instr.qubits[0]); break;
            case T::Sdg:     apply_single_qubit_gate(qs, gate_Sdg(),instr.qubits[0]); break;
            case T::T:       apply_single_qubit_gate(qs, gate_T(),  instr.qubits[0]); break;
            case T::Tdg:     apply_single_qubit_gate(qs, gate_Tdg(),instr.qubits[0]); break;
            case T::P:       apply_single_qubit_gate(qs, gate_P(instr.angle),  instr.qubits[0]); break;
            case T::Rx:      apply_single_qubit_gate(qs, gate_Rx(instr.angle), instr.qubits[0]); break;
            case T::Ry:      apply_single_qubit_gate(qs, gate_Ry(instr.angle), instr.qubits[0]); break;
            case T::Rz:      apply_single_qubit_gate(qs, gate_Rz(instr.angle), instr.qubits[0]); break;
            case T::CX:      apply_cnot(qs,    instr.qubits[0], instr.qubits[1]); break;
            case T::CZ:      apply_cz(qs,      instr.qubits[0], instr.qubits[1]); break;
            case T::SWAP:    apply_swap(qs,    instr.qubits[0], instr.qubits[1]); break;
            case T::Toffoli: apply_toffoli(qs, instr.qubits[0], instr.qubits[1], instr.qubits[2]); break;
            case T::Barrier: break;  // no-op
        }
    }

    // ---- Reporting --------------------------------------------------

    // Print a text-based circuit diagram
    void print_diagram() const {
        std::cout << "\nCircuit (" << n_ << " qubits, "
                  << instructions_.size() << " instructions):\n";
        for (int q = 0; q < n_; ++q) {
            std::cout << "q[" << q << "]: ";
            for (const auto& instr : instructions_) {
                if (instr.type == Instruction::Type::Barrier) {
                    std::cout << " | ";
                    continue;
                }
                bool involves = false;
                for (int idx : instr.qubits) if (idx == q) involves = true;
                if (involves)
                    std::cout << "[" << instr.label << "]";
                else
                    std::cout << "─────";
            }
            std::cout << "\n";
        }
        std::cout << "\n";
    }

    int depth() const { return (int)instructions_.size(); }

private:
    int n_;
    std::vector<Instruction> instructions_;

    void add(Instruction instr) { instructions_.push_back(std::move(instr)); }

    static std::string fmt(double v) {
        std::ostringstream ss;
        ss << std::setprecision(3) << v;
        return ss.str();
    }
};

} // namespace qsim
