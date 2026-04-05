#pragma once
#include "types.hpp"
#include <iostream>
#include <iomanip>
#include <random>
#include <cassert>
#include <bitset>

// ------------------------------------------------------------
// state_vector.hpp
//
// Represents a pure quantum state |ψ⟩ of n qubits as a
// normalised complex vector of dimension 2^n.
//
// Index convention: qubit 0 is the MOST significant bit.
//   n=2: index 0 = |00⟩, 1 = |01⟩, 2 = |10⟩, 3 = |11⟩
// ------------------------------------------------------------

namespace qsim {

class QuantumState {
public:
    // ---- Construction -----------------------------------------------

    // Initialise to |0...0⟩ (all amplitudes zero except index 0)
    explicit QuantumState(int num_qubits)
        : n_(num_qubits), dim_(1 << num_qubits), amplitudes_(1 << num_qubits, Complex(0,0))
    {
        if (num_qubits < 1 || num_qubits > 20)
            throw std::invalid_argument("num_qubits must be between 1 and 20");
        amplitudes_[0] = Complex(1, 0);   // |0...0⟩
    }

    // Initialise from a pre-built amplitude vector (must have length 2^n)
    QuantumState(int num_qubits, StateVector amplitudes)
        : n_(num_qubits), dim_(1 << num_qubits), amplitudes_(std::move(amplitudes))
    {
        if ((int)amplitudes_.size() != dim_)
            throw std::invalid_argument("Amplitude vector has wrong length");
        normalise();
    }

    // ---- Accessors --------------------------------------------------

    int num_qubits() const { return n_; }
    int dim()        const { return dim_; }

    Complex  operator[](int idx) const { return amplitudes_.at(idx); }
    Complex& operator[](int idx)       { return amplitudes_.at(idx); }

    const StateVector& amplitudes() const { return amplitudes_; }
          StateVector& amplitudes()       { return amplitudes_; }

    // ---- Norm & normalisation ---------------------------------------

    double norm() const {
        double s = 0;
        for (auto& a : amplitudes_) s += std::norm(a);  // std::norm = |a|^2
        return std::sqrt(s);
    }

    void normalise() {
        double n = norm();
        if (n < EPS) throw std::runtime_error("State vector has zero norm");
        for (auto& a : amplitudes_) a /= n;
    }

    bool is_normalised() const { return std::abs(norm() - 1.0) < EPS; }

    // ---- Measurement ------------------------------------------------

    // Measure the full register; returns the observed basis state index.
    // The state collapses to |result⟩ after measurement.
    int measure() {
        assert(is_normalised());
        // Build CDF
        std::vector<double> cdf(dim_);
        cdf[0] = std::norm(amplitudes_[0]);
        for (int i = 1; i < dim_; ++i)
            cdf[i] = cdf[i-1] + std::norm(amplitudes_[i]);

        // Sample
        static std::mt19937_64 rng{ std::random_device{}() };
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        double r = dist(rng);

        int outcome = dim_ - 1;
        for (int i = 0; i < dim_; ++i)
            if (r <= cdf[i]) { outcome = i; break; }

        // Collapse
        std::fill(amplitudes_.begin(), amplitudes_.end(), Complex(0,0));
        amplitudes_[outcome] = Complex(1, 0);

        return outcome;
    }

    // Measure a single qubit (index q, 0 = most significant).
    // Returns 0 or 1; collapses only that qubit.
    int measure_qubit(int q) {
        if (q < 0 || q >= n_)
            throw std::out_of_range("Qubit index out of range");

        // Probability of qubit q being |1⟩
        double prob1 = 0;
        int bit_pos = n_ - 1 - q;   // position in bitstring (LSB = 0)
        for (int i = 0; i < dim_; ++i)
            if ((i >> bit_pos) & 1) prob1 += std::norm(amplitudes_[i]);

        static std::mt19937_64 rng{ std::random_device{}() };
        std::uniform_real_distribution<double> dist(0.0, 1.0);
        int outcome = (dist(rng) < prob1) ? 1 : 0;

        // Project and renormalise
        double norm_sq = (outcome == 1) ? prob1 : (1.0 - prob1);
        for (int i = 0; i < dim_; ++i) {
            if (((i >> bit_pos) & 1) != outcome)
                amplitudes_[i] = Complex(0, 0);
            else
                amplitudes_[i] /= std::sqrt(norm_sq);
        }
        return outcome;
    }

    // ---- Probability query (non-destructive) ------------------------

    // Probability of a given basis state
    double probability(int basis_idx) const {
        return std::norm(amplitudes_.at(basis_idx));
    }

    // Probability distribution over all basis states
    std::vector<double> probabilities() const {
        std::vector<double> p(dim_);
        for (int i = 0; i < dim_; ++i) p[i] = std::norm(amplitudes_[i]);
        return p;
    }

    // ---- Printing ---------------------------------------------------

    void print(bool show_zero = false) const {
        std::cout << std::fixed << std::setprecision(4);
        for (int i = 0; i < dim_; ++i) {
            double prob = std::norm(amplitudes_[i]);
            if (!show_zero && prob < EPS) continue;

            // Print basis label |010...⟩
            std::cout << "|";
            for (int b = n_-1; b >= 0; --b)
                std::cout << ((i >> b) & 1);
            std::cout << "⟩  ";

            // Print amplitude
            double re = amplitudes_[i].real(), im = amplitudes_[i].imag();
            std::cout << "(" << std::setw(7) << re << " + " << std::setw(7) << im << "i)";
            std::cout << "  p=" << std::setw(6) << prob << "\n";
        }
    }

private:
    int        n_;           // number of qubits
    int        dim_;         // 2^n
    StateVector amplitudes_;
};

} // namespace qsim
