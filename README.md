# ERL-HUB: Post-Earthquake Multi-Agency Emergency Relief Logistics Hub

**Course:** Object-Oriented Programming Using C++ (CIC-211)  
**Institution:** Maharaja Agrasen Institute of Technology (Department of CSE)  
**Project Option:** Option 2 — Post-Earthquake Multi-Agency Emergency Relief Logistics Hub (`ERL-HUB`)  
**Standard:** C++17 (`-std=c++17 -Wall -Wextra -pedantic`)

## Overview
`ERL-HUB` is a modular C++17 console application simulating a regional emergency relief logistics hub after a major seismic disaster. It coordinates multi-agency transport units (all-terrain trucks, helicopters, quadcopters, amphibious boats, and hybrid medical units), manages critical relief cargo, prioritizes urgent dispatches, and persists audit logs to binary files.

## Project Structure
```text
CppProject/
├── .gitignore
├── Makefile
├── README.md
├── data/               # Sample supply data and runtime binary logs
│   └── logs/
├── include/            # Header files (.h)
├── src/                # Source files (.cpp)
└── tests/              # Verification / test files
```

## Build & Run
Using `g++` directly on Windows (PowerShell / CMD):
```powershell
mkdir build -Force
g++ -std=c++17 -Wall -Wextra -pedantic -static -Iinclude src/*.cpp -o build/erl_hub.exe
.\build\erl_hub.exe
```

Or using `mingw32-make` (if installed):
```powershell
mingw32-make run
```

## Implementation Progress
- [x] **Checkpoint 0:** Project setup, `.gitignore`, `Makefile`, starter `README.md`, and `main.cpp`
- [x] **Checkpoint 1:** Unit I — Namespaces, overloaded allocation, reference semantics, `IncidentCommander`
- [x] **Checkpoint 2:** Unit II — `ReliefCargo`, `DistributionDepot`, `TransportVehicle`, dynamic memory & operators
- [ ] **Checkpoint 3:** Unit III — Inheritance, diamond resolution (`virtual` base), containership, polymorphism
- [ ] **Checkpoint 4:** Unit IV — Exceptions, binary `std::fstream` persistence, `PriorityDispatchQueue<T>`, functors & manipulators
- [ ] **Checkpoint 5:** Sample data, interactive menu & full demo, final documentation
