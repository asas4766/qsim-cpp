#include "../include/circuit.hpp"
#include "../include/noise.hpp"
#include <iostream>
#include <iomanip>
#include <vector>

// ------------------------------------------------------------
// examples/spin_qubit_noise.cpp
//
// Simulates the effect of decoherence on a 2-qubit spin system.
// Directly relevant to Owais's quantum computing research on
// spin qubit control protocols and environmental noise.
//
// We model:
//   - Phase flip noise (T2 dephasing) — dominant in spin qubits
//   - Amplitude damping (T1 relaxation)
//   - Depolarising channel
//
// Study: How does noise degrade a Bell state as error rate grows?
// ------------------------------------------------------------

using namespace qsim;

// Create |Φ+⟩ Bell state and apply noise, return fidelity
double bell_state_fidelity_under_noise(double p_phase, double p_amp) {
    // Ideal Bell state
    QuantumCircuit ideal_qc(2);
    ideal_qc.h(0).cx(0, 1);
    QuantumState ideal = ideal_qc.run();

    // Noisy preparation: apply noise after each gate
    QuantumState noisy(2);
    NoiseModel noise;
    noise.p_phaseflip = p_phase;
    noise.p_amp_damp  = p_amp;

    // H on qubit 0
    apply_single_qubit_gate(noisy, gate_H(), 0);
    noise.apply(noisy, 0);

    // CNOT
    apply_cnot(noisy, 0, 1);
    noise.apply(noisy, 0);
    noise.apply(noisy, 1);

    // Compute fidelity F = |⟨ideal|noisy⟩|^2
    Complex overlap(0, 0);
    for (int i = 0; i < noisy.dim(); ++i)
        overlap += std::conj(ideal[i]) * noisy[i];
    return std::norm(overlap);
}

// Monte Carlo fidelity estimate (average over many runs)
double mc_fidelity(double p_phase, double p_amp, int shots = 500) {
    double total = 0;
    for (int i = 0; i < shots; ++i)
        total += bell_state_fidelity_under_noise(p_phase, p_amp);
    return total / shots;
}

int main() {
    std::cout << "=== Spin Qubit Noise Study ===\n";
    std::cout << "Effect of dephasing (T2) noise on Bell state fidelity\n\n";

    std::cout << std::setw(14) << "p_phase" << std::setw(14) << "p_amp"
              << std::setw(16) << "Fidelity\n";
    std::cout << std::string(44, '-') << "\n";

    std::vector<double> p_vals = {0.0, 0.01, 0.02, 0.05, 0.10, 0.20};
    for (double p : p_vals) {
        double f = mc_fidelity(p, p/2, 300);
        std::cout << std::setw(14) << std::fixed << std::setprecision(3) << p
                  << std::setw(14) << p/2
                  << std::setw(16) << std::setprecision(4) << f << "\n";
    }

    std::cout << "\n--- Rabi oscillation under noise ---\n";
    std::cout << "Applying repeated Rx(π/16) rotations with phase noise p=0.02\n\n";

    double p_noise = 0.02;
    QuantumState qs(1);
    NoiseModel noise;
    noise.p_phaseflip = p_noise;

    std::cout << std::setw(6) << "Step" << std::setw(14) << "P(|1⟩)\n";
    std::cout << std::string(20, '-') << "\n";

    for (int step = 0; step <= 16; ++step) {
        double p1 = qs.probability(1);
        std::cout << std::setw(6) << step << std::setw(14)
                  << std::fixed << std::setprecision(4) << p1 << "\n";
        if (step < 16) {
            apply_single_qubit_gate(qs, gate_Rx(PI / 16), 0);
            noise.apply(qs, 0);
            qs.normalise();
        }
    }

    return 0;
}
