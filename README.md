# ERL-HUB: Post-Earthquake Multi-Agency Emergency Relief Logistics Hub

**Course:** Object-Oriented Programming Using C++ (CIC-211)  
**Institution:** Maharaja Agrasen Institute of Technology (Department of CSE)  
**Project Option:** Option 2 — Post-Earthquake Multi-Agency Emergency Relief Logistics Hub (`ERL-HUB`)  
**Standard:** C++17 (`-std=c++17 -Wall -Wextra -pedantic`)

## Overview
`ERL-HUB` is a modular C++17 console application simulating a regional emergency relief logistics hub after a major seismic disaster. It coordinates multi-agency transport units (helicopters, all-terrain trucks, amphibious boats, and hybrid amphibious medical units), manages critical relief cargo, prioritizes urgent medical dispatches, enforces safety exceptions, and persists binary audit logs atomically.

## CIC-211 Syllabus Mapping

| Syllabus Unit | Key Concepts Demonstrated | Implementation Files |
| :--- | :--- | :--- |
| **Unit I** | Namespaces (`ReliefOps::Inventory`, `ReliefOps::Logistics`), inline utility functions, overloaded `allocateSupply()`, call/return by reference, `friend class IncidentCommander` | `include/LogisticsUtils.h`, `src/LogisticsUtils.cpp` |
| **Unit II** | Encapsulated ADTs (`ReliefCargo`, `DistributionDepot`, `TransportVehicle`), static analytics, dynamic manifest arrays, deep copy constructor, `operator=`, destructor, `+=`, `-=`, `==`, `<<`, `>>` | `include/ReliefCargo.h`, `include/DistributionDepot.h`, `include/TransportVehicle.h` |
| **Unit III** | Abstract `ReliefVehicle` base class, `AerialTransport`, `GroundConvoy`, `AmphibiousCraft`, diamond resolution via `virtual` base in `AmphibiousMedicalUnit`, containership (`GPSBeacon`, `EmergencyLifeSupportUnit`), runtime polymorphism & virtual destructors | `include/VehicleComponents.h`, `include/ReliefVehicles.h`, `src/ReliefVehicles.cpp` |
| **Unit IV** | Custom `std::exception` hierarchy (`CargoOverweightException`, `FuelDepletionException`, `DamagedCorridorException`), binary `std::fstream` atomic logging, `PriorityDispatchQueue<T>`, `UrgentMedicalComparator` functor, `std::unordered_map`, custom I/O manipulators | `include/Exceptions.h`, `include/PriorityDispatch.h`, `include/AuditLogger.h`, `src/AuditLogger.cpp` |

## Project Structure
```text
CppProject/
├── .gitignore
├── Makefile
├── README.md
├── data/
│   ├── sample_cargo.txt        # Initial post-earthquake relief supply dataset
│   └── logs/                   # Binary transit audit logs (transit_audit.bin)
├── include/                    # Modular C++17 header files
├── src/                        # Implementation files & CLI entry point
└── tests/
```

## Build & Run
Compile all sources with `g++` (Windows PowerShell / CMD):
```powershell
New-Item -ItemType Directory -Force -Path build | Out-Null
g++ -std=c++17 -Wall -Wextra -pedantic -static -Iinclude src/*.cpp -o build/erl_hub.exe
```

Run in **interactive menu mode**:
```powershell
.\build\erl_hub.exe
```

Run in **automated end-to-end demo mode** (exercises Units I–IV):
```powershell
.\build\erl_hub.exe --demo
```

Or using `mingw32-make`:
```powershell
mingw32-make run
```

## Checkpoints Completed
- [x] **Checkpoint 0:** Project setup, `.gitignore`, `Makefile`, starter `README.md`, and `main.cpp`
- [x] **Checkpoint 1:** Unit I — Namespaces, overloaded allocation, reference semantics, `IncidentCommander`
- [x] **Checkpoint 2:** Unit II — `ReliefCargo`, `DistributionDepot`, `TransportVehicle`, dynamic memory & operators
- [x] **Checkpoint 3:** Unit III — Inheritance, diamond resolution (`virtual` base), containership, polymorphism
- [x] **Checkpoint 4:** Unit IV — Exceptions, binary `std::fstream` persistence, `PriorityDispatchQueue<T>`, functors & manipulators
- [x] **Checkpoint 5:** Sample data (`data/sample_cargo.txt`), interactive CLI + `--demo` mode, and final documentation
