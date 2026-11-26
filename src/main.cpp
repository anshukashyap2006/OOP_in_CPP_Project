#include "AuditLogger.h"
#include "DistributionDepot.h"
#include "Exceptions.h"
#include "LogisticsUtils.h"
#include "PriorityDispatch.h"
#include "ReliefCargo.h"
#include "ReliefVehicles.h"
#include "TransportVehicle.h"

#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <string>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace {

constexpr std::string_view kAppTitle =
    "Post-Earthquake Multi-Agency Emergency Relief Logistics Hub (ERL-HUB)";
constexpr std::string_view kVersion = "v1.0.0";
constexpr const char* kSampleCargoPath = "data/sample_cargo.txt";
constexpr const char* kAuditLogPath = "data/logs/transit_audit.bin";

void loadSampleCargoIntoDepot(ReliefOps::Inventory::DistributionDepot& depot,
                              const std::string& filePath) {
    std::ifstream in(filePath);
    if (!in.is_open()) {
        std::cout << "[WARN] Could not open " << filePath << ". Using built-in defaults.\n";
        depot += ReliefOps::Inventory::ReliefCargo{"CRG-101", "Ration_Kits", 150, 5.0, 2};
        depot += ReliefOps::Inventory::ReliefCargo{"CRG-102", "Trauma_Triage_Medicine", 40, 1.5, 3};
        return;
    }

    std::string line;
    while (std::getline(in, line)) {
        if (line.empty() || line[0] == '#') {
            continue;
        }
        std::istringstream iss(line);
        ReliefOps::Inventory::ReliefCargo cargo;
        if (iss >> cargo) {
            depot += cargo;
        }
    }
}

void runFullSimulation(ReliefOps::Inventory::DistributionDepot& depot,
                       ReliefOps::Inventory::TriageReserve& reserve,
                       std::vector<ReliefOps::Logistics::TransitAuditRecord>& auditLog) {
    using namespace ReliefOps;
    using namespace ReliefOps::Inventory;
    using namespace ReliefOps::Logistics;

    std::cout << "\n--- [1] UNIT I: Namespaces, Inline Utils, Overloading & Friend Override ---\n";
    const double distKm = calculateGridDistanceKm(10.0, 20.0, 46.0, 68.0);
    std::cout << "Grid Distance: " << distKm
              << " km | Est. Fuel: " << estimateRequiredFuelLiters(distKm, 2.5)
              << " L | Payload Utilization: " << calculatePayloadUtilization(1800.0, 2500.0) << "%\n";

    StockRecord fieldStock{"Ration_Kits", 120, 5.0, 0.04};
    updateStockInPlace(fieldStock, 30);
    allocateSupply(fieldStock, 40, 2.5);

    StockRecord medStock{"Trauma_Medicine", 35, 1.5, 0.02};
    allocateSupply(medStock, 40, TriageLevel::Critical, "SECTOR-NORTH-04");

    IncidentCommander commander{"CMD-RATHORE", "NDRF"};
    std::cout << "Locked Reserve Kits (via IncidentCommander): "
              << commander.inspectLockedReserve(reserve) << "\n";
    commander.overrideCriticalTriage(reserve, 10, "SECTOR-NORTH-04");

    std::cout << "\n--- [2] UNIT II: Depot Inventory, Dynamic Manifest & Operators ---\n";
    std::cout << depot;

    TransportVehicle truck{"TRK-NDRF-01", "NDRF", 3000.0, 2};
    ReliefCargo batch1{"CRG-101", "Ration_Kits", 50, 5.0, 2};
    ReliefCargo batch2{"CRG-102", "Trauma_Triage_Medicine", 20, 1.5, 3};
    depot -= batch1;
    depot -= batch2;
    truck.addCargoToManifest(batch1);
    truck.addCargoToManifest(batch2);

    TransportVehicle truckCopy = truck;
    std::cout << "Deep Copy Manifest Match (truck == truckCopy): "
              << (truck == truckCopy ? "YES" : "NO") << "\n";
    std::cout << "Active Depots: " << DistributionDepot::getActiveDepotCount()
              << " | Operational Vehicles: " << TransportVehicle::getTotalOperationalVehicles()
              << " | Total Dispatched: " << DistributionDepot::getTotalDispatchedMetricTons()
              << " metric tons\n";

    std::cout << "\n--- [3] UNIT III: Polymorphic Fleet & Diamond Inheritance ---\n";
    std::vector<ReliefVehicle*> fleet;
    fleet.push_back(new AerialTransport(
        "HELI-IAF-07", 450.0, 220.0, GPSBeacon{"GPS-A1", 30.31, 78.03}, 4500.0));
    fleet.push_back(new GroundConvoy(
        "TRK-NDRF-12", 260.0, 250.0, GPSBeacon{"GPS-G2", 30.35, 78.10}, true));
    fleet.push_back(new AmphibiousCraft(
        "BOAT-NDRF-03", 180.0, 120.0, GPSBeacon{"GPS-W3", 30.29, 78.08}, 2.0));
    fleet.push_back(new AmphibiousMedicalUnit(
        "AMPH-MED-01",
        300.0,
        180.0,
        GPSBeacon{"GPS-H4", 30.40, 78.15},
        true,
        2.5,
        EmergencyLifeSupportUnit{"LSU-01", 6, 95.0}));

    for (const ReliefVehicle* unit : fleet) {
        unit->printDispatchSummary();
        const bool viable = unit->evaluateRoute(95.0, true, true);
        std::cout << "    -> Flooded/Damaged Corridor (95 km): "
                  << (viable ? "APPROVED" : "BLOCKED") << "\n";
    }
    for (ReliefVehicle* unit : fleet) {
        delete unit;
    }
    fleet.clear();

    std::cout << "\n--- [4] UNIT IV: Exceptions, Priority Queue, STL & Binary Persistence ---\n";
    try {
        throw CargoOverweightException("TRK-NDRF-01", 3400.0, 3000.0);
    } catch (const std::exception& ex) {
        std::cout << "Exception Handled -> " << ex.what() << "\n";
    }

    PriorityDispatchQueue<ReliefCargo, UrgentMedicalComparator> pq;
    for (const auto& item : depot.getStockList()) {
        pq.push(item);
    }

    std::unordered_map<std::string, std::vector<ReliefCargo>> sectorMap;
    std::cout << manifestHeader;
    while (!pq.empty()) {
        ReliefCargo next = pq.pop();
        printCargoTableRow(std::cout, next);
        sectorMap["SECTOR-NORTH-04"].push_back(next);
        auditLog.push_back(AuditLogger::makeRecord("AMPH-MED-01",
                                                   "SECTOR-NORTH-04",
                                                   next.getCargoId(),
                                                   next.getQuantity(),
                                                   next.getTotalWeightKg(),
                                                   next.getPriorityLevel(),
                                                   true));
    }
    std::cout << manifestRule;
    std::cout << "Sector Map Entries (SECTOR-NORTH-04): "
              << sectorMap["SECTOR-NORTH-04"].size() << " batches\n";

    if (AuditLogger::saveRecordsAtomic(kAuditLogPath, auditLog)) {
        const auto loaded = AuditLogger::loadRecords(kAuditLogPath);
        std::cout << "Binary Audit Log Saved & Verified (" << loaded.size()
                  << " records at " << kAuditLogPath << ")\n";
    }
}

void printMenu() {
    std::cout << "\n==================== ERL-HUB COMMAND MENU ====================\n"
              << "  1. Run Full End-to-End Simulation (Units I - IV)\n"
              << "  2. View Staging Depot Inventory\n"
              << "  3. Restock Cargo to Depot (+=)\n"
              << "  4. Commander Critical Triage Override (friend class)\n"
              << "  5. Load & Display Binary Transit Audit Logs\n"
              << "  0. Exit\n"
              << "==============================================================\n"
              << "Select option: ";
}

}  // namespace

int main(int argc, char* argv[]) {
    using namespace ReliefOps::Inventory;
    using namespace ReliefOps::Logistics;

    std::cout << "====================================================================\n";
    std::cout << "  " << kAppTitle << "\n";
    std::cout << "  Release: " << kVersion << " | Standard: C++17\n";
    std::cout << "====================================================================\n";

    DistributionDepot mainDepot{"DEP-NORTH", "Dehradun Regional Staging Hub"};
    loadSampleCargoIntoDepot(mainDepot, kSampleCargoPath);
    TriageReserve centralReserve{"RES-NDRF-01", 60, true};
    std::vector<TransitAuditRecord> auditLog = AuditLogger::loadRecords(kAuditLogPath);

    if (argc > 1 && std::string_view(argv[1]) == "--demo") {
        runFullSimulation(mainDepot, centralReserve, auditLog);
        return 0;
    }

    int choice = -1;
    while (true) {
        printMenu();
        if (!(std::cin >> choice)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "[ERROR] Invalid input. Enter a number.\n";
            continue;
        }

        if (choice == 0) {
            std::cout << "Shutting down ERL-HUB. Stay safe.\n";
            break;
        }

        switch (choice) {
            case 1:
                runFullSimulation(mainDepot, centralReserve, auditLog);
                break;
            case 2:
                std::cout << "\n" << mainDepot;
                break;
            case 3: {
                std::string id, name;
                int qty = 0, prio = 1;
                double wt = 0.0;
                std::cout << "Enter <CargoID> <ItemName> <Qty> <UnitWeightKg> <Priority(1-3)>: ";
                if (std::cin >> id >> name >> qty >> wt >> prio) {
                    mainDepot += ReliefCargo{id, name, qty, wt, prio};
                    std::cout << "[OK] Depot restocked.\n";
                } else {
                    std::cin.clear();
                    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                    std::cout << "[ERROR] Invalid cargo entry.\n";
                }
                break;
            }
            case 4: {
                int kits = 0;
                std::string sector;
                std::cout << "Enter <UnitsNeeded> <SectorCode>: ";
                if (std::cin >> kits >> sector) {
                    IncidentCommander cmd{"CMD-RATHORE", "NDRF"};
                    cmd.overrideCriticalTriage(centralReserve, kits, sector);
                }
                break;
            }
            case 5: {
                const auto records = AuditLogger::loadRecords(kAuditLogPath);
                std::cout << "\n[Binary Audit Log] Found " << records.size() << " records:\n";
                for (const auto& rec : records) {
                    std::cout << "  " << rec.vehicleId << " -> " << rec.sectorCode
                              << " | " << rec.cargoId << " x" << rec.quantity
                              << " (" << rec.payloadKg << " kg) | Prio=" << rec.priority << "\n";
                }
                break;
            }
            default:
                std::cout << "[WARN] Unknown option.\n";
                break;
        }
    }

    return 0;
}
