#include "DistributionDepot.h"
#include "LogisticsUtils.h"
#include "ReliefCargo.h"
#include "TransportVehicle.h"

#include <iostream>
#include <sstream>
#include <string_view>

namespace {
constexpr std::string_view kAppTitle =
    "Post-Earthquake Multi-Agency Emergency Relief Logistics Hub (ERL-HUB)";
constexpr std::string_view kVersion = "v0.3.0-unit2";
}  // namespace

int main() {
    using namespace ReliefOps::Inventory;
    using namespace ReliefOps::Logistics;

    std::cout << "====================================================================\n";
    std::cout << "  " << kAppTitle << "\n";
    std::cout << "  Build: " << kVersion << " | Standard: C++17\n";
    std::cout << "====================================================================\n\n";

    // --- Unit I Quick Check ---
    const double distKm = calculateGridDistanceKm(10.0, 20.0, 46.0, 68.0);
    std::cout << "[Unit I] Route Distance: " << distKm
              << " km | Est. Fuel: " << estimateRequiredFuelLiters(distKm, 2.5) << " L\n\n";

    // --- Unit II: Encapsulation, Dynamic Memory & Operator Overloading ---
    DistributionDepot northDepot{"DEP-NORTH", "Dehradun Staging Hub"};
    ReliefCargo rations{"CRG-01", "Ration_Kits", 200, 5.0, 2};
    ReliefCargo waterTanks{"CRG-02", "Clean_Water_Tanks", 50, 20.0, 3};
    ReliefCargo blankets{"CRG-03", "Thermal_Blankets", 300, 1.5, 1};

    // Operator += to restock supplies
    northDepot += rations;
    northDepot += waterTanks;
    northDepot += blankets;
    northDepot += ReliefCargo{"CRG-01", "Ration_Kits", 50, 5.0, 2};  // merges duplicate cargo

    std::cout << "[Unit II - Restocked Depot]\n" << northDepot << "\n";

    // Dynamic manifest on TransportVehicle
    TransportVehicle truck1{"TRK-NDRF-01", "NDRF", 3000.0, 2};
    ReliefCargo dispatchRations{"CRG-01", "Ration_Kits", 100, 5.0, 2};
    ReliefCargo dispatchWater{"CRG-02", "Clean_Water_Tanks", 20, 20.0, 3};

    // Deduct from depot (-=) and load onto vehicle
    northDepot -= dispatchRations;
    northDepot -= dispatchWater;
    truck1.addCargoToManifest(dispatchRations);
    truck1.addCargoToManifest(dispatchWater);

    // Stream extraction (>>) to deserialize an extra cargo entry into vehicle manifest
    std::istringstream manifestStream("CRG-04 Trauma_Medicine 30 2.0 3");
    manifestStream >> truck1;

    std::cout << "[Unit II - Loaded Vehicle]\n" << truck1 << "\n";

    // Deep copy constructor & == manifest identity verification
    TransportVehicle truckBackup = truck1;
    std::cout << "[Unit II - Deep Copy Check] Manifests identical (truck1 == truckBackup)? "
              << (truck1 == truckBackup ? "YES" : "NO") << "\n";

    truckBackup.addCargoToManifest(ReliefCargo{"CRG-03", "Thermal_Blankets", 40, 1.5, 1});
    std::cout << "[Unit II - After Modifying Copy] Manifests identical? "
              << (truck1 == truckBackup ? "YES" : "NO") << "\n\n";

    // Static analytics
    std::cout << "[Unit II - Static Analytics] Active Depots: "
              << DistributionDepot::getActiveDepotCount()
              << " | Operational Vehicles: "
              << TransportVehicle::getTotalOperationalVehicles()
              << " | Total Dispatched: "
              << DistributionDepot::getTotalDispatchedMetricTons() << " metric tons\n";

    return 0;
}
