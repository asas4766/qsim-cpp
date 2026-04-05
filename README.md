# qsim-cpp

A quantum circuit simulator written from scratch in C++20.

Simulates pure quantum states as complex amplitude vectors, supports a full gate library, implements canonical quantum algorithms, and models physically relevant noise channels (phase flip, amplitude damping, depolarising) motivated by spin-qubit decoherence.

## Features

- **State vector simulation** — exact complex arithmetic, up to ~20 qubits
- **Gate library** — H, X, Y, Z, S, T, P(φ), Rx, Ry, Rz, CNOT, CZ, SWAP, Toffoli
- **Measurement** — full register and single-qubit projective measurement with wavefunction collapse
- **Quantum algorithms** — Grover's search, Deutsch-Jozsa
- **Noise channels** — phase flip (T₂ dephasing), amplitude damping (T₁), depolarising
- **Spin-qubit noise study** — Bell-state fidelity degradation under realistic error rates
- **29 passing unit tests**

## Project Structure

```
qsim-cpp/
├── include/
│   ├── types.hpp            # Complex types, constants
│   ├── state_vector.hpp     # QuantumState class
│   ├── gate.hpp             # Gate matrices + application functions
│   ├── circuit.hpp          # QuantumCircuit (main user-facing API)
│   ├── noise.hpp            # NoiseModel (T1/T2 decoherence)
│   └── algorithms/
│       ├── deutsch_jozsa.hpp
│       └── grover.hpp
├── examples/
│   ├── bell_state.cpp       # Entanglement demo
│   ├── teleportation.cpp    # Quantum teleportation
│   ├── grover_demo.cpp      # Grover's search + scaling study
│   ├── deutsch_jozsa_demo.cpp
│   └── spin_qubit_noise.cpp # Decoherence study (T1/T2)
├── tests/
│   └── test_gates.cpp       # Unit tests
└── CMakeLists.txt
```

## Build

**Prerequisites:** g++ (C++20), CMake 3.16+ (or g++ directly)

### With CMake
```bash
mkdir build && cd build
cmake .. -DCMAKE_BUILD_TYPE=Release
make -j4
ctest           # run unit tests
```

### Without CMake
```bash
mkdir build
# Tests
g++ -std=c++20 -O2 -Iinclude tests/test_gates.cpp -o build/test_gates
./build/test_gates

# Examples
g++ -std=c++20 -O2 -Iinclude examples/bell_state.cpp       -o build/bell_state
g++ -std=c++20 -O2 -Iinclude examples/grover_demo.cpp      -o build/grover_demo
g++ -std=c++20 -O2 -Iinclude examples/deutsch_jozsa_demo.cpp -o build/dj_demo
g++ -std=c++20 -O2 -Iinclude examples/teleportation.cpp    -o build/teleportation
g++ -std=c++20 -O2 -Iinclude examples/spin_qubit_noise.cpp -o build/spin_qubit_noise
```

## Quick Start

```cpp
#include "circuit.hpp"
using namespace qsim;

// Create a Bell state |Φ+⟩ = (|00⟩ + |11⟩)/√2
QuantumCircuit qc(2);
qc.h(0).cx(0, 1);

QuantumState result = qc.run();
result.print();
// |00⟩  ( 0.7071 +  0.0000i)  p=0.5000
// |11⟩  ( 0.7071 +  0.0000i)  p=0.5000

int outcome = result.measure();   // collapses to |00⟩ or |11⟩
```

## Algorithms

### Grover's Search
Finds a marked element in an unstructured database of N=2ⁿ items in O(√N) queries vs O(N) classical.

```
n=3, N=8, target=5 (|101⟩), iterations=2
After iteration 1:  P(target) = 0.7812
After iteration 2:  P(target) = 0.9453
Measurement: SUCCESS
```

### Deutsch-Jozsa
Determines in a single query whether an oracle is constant or balanced (vs exponential classical worst case).

## Noise Modelling

Motivated by spin-qubit decoherence (T₁ relaxation and T₂ dephasing are the dominant error channels in semiconductor spin-qubit devices):

```
p_phase   p_amp    Bell-state fidelity
0.000     0.000    1.0000    (ideal)
0.010     0.005    0.9683
0.050     0.025    0.8317
0.100     0.050    0.6867
0.200     0.100    0.5200
```

## Design Notes

- **Header-only core** — `types.hpp`, `state_vector.hpp`, `gate.hpp`, `circuit.hpp` require no compiled library
- **Index convention** — qubit 0 is the most significant bit; basis index `i` corresponds to bitstring `bin(i)` with qubit 0 at the left
- **Gate application** — single-qubit gates iterate over pairs of basis states differing only in the target bit, avoiding full 2ⁿ × 2ⁿ matrix storage
- **Noise model** — stochastic Kraus/quantum-jump approach; each channel is applied independently per gate per qubit

## Possible Extensions

- Quantum Fourier Transform (QFT) and Shor's algorithm
- Density matrix formalism for mixed states
- CUDA backend for GPU-accelerated simulation (NVIDIA CUDA-Q compatible interface)
- OpenQASM 2.0 parser/exporter
- Variational Quantum Eigensolver (VQE)
