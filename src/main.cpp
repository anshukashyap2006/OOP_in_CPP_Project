#include "LogisticsUtils.h"

#include <iostream>
#include <string_view>

namespace {
constexpr std::string_view kAppTitle =
    "Post-Earthquake Multi-Agency Emergency Relief Logistics Hub (ERL-HUB)";
constexpr std::string_view kVersion = "v0.2.0-unit1";
}  // namespace

int main() {
    using namespace ReliefOps::Inventory;
    using namespace ReliefOps::Logistics;

    std::cout << "====================================================================\n";
    std::cout << "  " << kAppTitle << "\n";
    std::cout << "  Build: " << kVersion << " | Standard: C++17\n";
    std::cout << "====================================================================\n\n";

    // 1. Inline utility calculations
    const double distKm = calculateGridDistanceKm(10.0, 20.0, 46.0, 68.0);
    const double fuelNeeded = estimateRequiredFuelLiters(distKm, 2.5);
    const double loadPct = calculatePayloadUtilization(1800.0, 2500.0);
    std::cout << "[Unit I - Inline Utils] Route Distance: " << distKm
              << " km | Est. Fuel: " << fuelNeeded
              << " L | Payload Utilization: " << loadPct << "%\n\n";

    // 2. Call by reference & return by reference
    StockRecord rationKits{"Ration Kits", 120, 5.0, 0.04};
    updateStockInPlace(rationKits, 30).unitWeightKg = 5.2;  // chained via reference return
    std::cout << "[Unit I - Reference Update] " << rationKits.itemName
              << " stock=" << rationKits.availableUnits
              << ", unitWeight=" << rationKits.unitWeightKg << " kg\n";

    MissionParams mission{"MSN-101", distKm, 2500.0, 2};
    escalateMissionPriority(mission, 3, 15.0);
    std::cout << "[Unit I - Mission Ref] " << mission.missionId
              << " | New Priority=" << mission.priorityScore
              << " | Updated Distance=" << mission.distanceKm << " km\n\n";

    // 3. Function overloading: volume-based vs. medical triage
    allocateSupply(rationKits, 50, 3.0);

    StockRecord traumaMedicine{"Trauma Triage Medicine", 40, 1.5, 0.02};
    allocateSupply(traumaMedicine, 45, TriageLevel::Critical, "SECTOR-NORTH-04");
    std::cout << "\n";

    // 4. Friend class IncidentCommander overriding locked reserve
    TriageReserve centralReserve{"RES-NDRF-01", 60, true};
    if (!centralReserve.requestStandardRelease(15)) {
        std::cout << "[Standard Request] Denied: reserve "
                  << centralReserve.getReserveCode() << " is under lockdown.\n";
    }

    IncidentCommander commander{"CMD-RATHORE", "NDRF"};
    std::cout << "[Commander Inspect] Private reserve count = "
              << commander.inspectLockedReserve(centralReserve) << " kits\n";
    commander.overrideCriticalTriage(centralReserve, 15, "SECTOR-NORTH-04");

    return 0;
}
