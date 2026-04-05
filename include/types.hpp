#pragma once
#include <complex>
#include <vector>
#include <string>
#include <stdexcept>
#include <cmath>

// ------------------------------------------------------------
// types.hpp — Fundamental type aliases for qsim-cpp
// All quantum state amplitudes are complex<double>.
// A state vector of n qubits has 2^n amplitudes.
// ------------------------------------------------------------

namespace qsim {

using Complex     = std::complex<double>;
using StateVector = std::vector<Complex>;
using Matrix      = std::vector<std::vector<Complex>>;

// Convenience constants
constexpr double INV_SQRT2 = 0.7071067811865475;   // 1/sqrt(2)
constexpr double PI        = 3.141592653589793;

// Tolerance for floating-point comparisons
constexpr double EPS = 1e-10;

// Helper: |0⟩ and |1⟩ basis states
inline StateVector ket_zero() { return { Complex(1,0), Complex(0,0) }; }
inline StateVector ket_one()  { return { Complex(0,0), Complex(1,0) }; }

} // namespace qsim
