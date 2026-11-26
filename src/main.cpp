#include "AuditLogger.h"
#include "DistributionDepot.h"
#include "Exceptions.h"
#include "LogisticsUtils.h"
#include "PriorityDispatch.h"
#include "ReliefCargo.h"
#include "ReliefVehicles.h"
#include "TransportVehicle.h"

#include <iostream>
#include <string_view>
#include <unordered_map>
#include <vector>

namespace {
constexpr std::string_view kAppTitle =
    "Post-Earthquake Multi-Agency Emergency Relief Logistics Hub (ERL-HUB)";
constexpr std::string_view kVersion = "v0.5.0-unit4";
}  // namespace

int main() {
    using namespace ReliefOps;
    using namespace ReliefOps::Inventory;
    using namespace ReliefOps::Logistics;

    std::cout << "====================================================================\n";
    std::cout << "  " << kAppTitle << "\n";
    std::cout << "  Build: " << kVersion << " | Standard: C++17\n";
    std::cout << "====================================================================\n\n";

    // 1. Custom Exceptions (Unit IV)
    std::cout << "[Unit IV - Exception Handling]\n";
    try {
        const double attemptedLoadKg = 3400.0;
        const double maxLoadKg = 3000.0;
        if (attemptedLoadKg > maxLoadKg) {
            throw CargoOverweightException("TRK-NDRF-01", attemptedLoadKg, maxLoadKg);
        }
    } catch (const std::exception& ex) {
        std::cout << "  Caught -> " << ex.what() << "\n";
    }

    try {
        throw FuelDepletionException("HELI-IAF-07", 45.0, 171.0);
    } catch (const std::exception& ex) {
        std::cout << "  Caught -> " << ex.what() << "\n";
    }

    try {
        throw DamagedCorridorException("SECTOR-NORTH-04", "Bridge collapsed after aftershock");
    } catch (const std::exception& ex) {
        std::cout << "  Caught -> " << ex.what() << "\n\n";
    }

    // 2. PriorityDispatchQueue<T>, Custom Functor, unordered_map & Tabular Manipulators
    PriorityDispatchQueue<ReliefCargo, UrgentMedicalComparator> dispatchQueue;
    dispatchQueue.push(ReliefCargo{"CRG-03", "Thermal_Blankets", 150, 1.5, 1});
    dispatchQueue.push(ReliefCargo{"CRG-01", "Ration_Kits", 100, 5.0, 2});
    dispatchQueue.push(ReliefCargo{"CRG-04", "Trauma_Triage_Kits", 40, 2.0, 3});
    dispatchQueue.push(ReliefCargo{"CRG-02", "Clean_Water_Tanks", 25, 20.0, 3});

    std::unordered_map<std::string, std::vector<ReliefCargo>> sectorAllocations;
    std::vector<TransitAuditRecord> auditRecords;

    std::cout << "[Unit IV - Priority Dispatch Manifest (Custom Functor + Manipulators)]\n";
    std::cout << manifestHeader;
    while (!dispatchQueue.empty()) {
        ReliefCargo next = dispatchQueue.pop();
        printCargoTableRow(std::cout, next);
        sectorAllocations["SECTOR-NORTH-04"].push_back(next);
        auditRecords.push_back(AuditLogger::makeRecord("AMPH-MED-01",
                                                       "SECTOR-NORTH-04",
                                                       next.getCargoId(),
                                                       next.getQuantity(),
                                                       next.getTotalWeightKg(),
                                                       next.getPriorityLevel(),
                                                       true));
    }
    std::cout << manifestRule << "\n";

    std::cout << "[Unit IV - Sector Lookup (unordered_map)] SECTOR-NORTH-04 assigned "
              << sectorAllocations["SECTOR-NORTH-04"].size() << " cargo batches.\n\n";

    // 3. Binary std::fstream Persistence with Atomic File Updates
    const std::string auditPath = "data/logs/transit_audit.bin";
    if (AuditLogger::saveRecordsAtomic(auditPath, auditRecords)) {
        std::cout << "[Unit IV - Binary Persistence] Saved " << auditRecords.size()
                  << " records atomically to " << auditPath << "\n";
    }

    const auto restored = AuditLogger::loadRecords(auditPath);
    std::cout << "[Unit IV - Binary Restore] Loaded " << restored.size()
              << " records from disk:\n";
    for (const auto& rec : restored) {
        std::cout << "  -> " << rec.vehicleId << " | " << rec.sectorCode
                  << " | " << rec.cargoId << " x" << rec.quantity
                  << " (" << rec.payloadKg << " kg) | Prio=" << rec.priority << "\n";
    }

    return 0;
}
