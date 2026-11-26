#include "DistributionDepot.h"
#include "LogisticsUtils.h"
#include "ReliefCargo.h"
#include "ReliefVehicles.h"
#include "TransportVehicle.h"

#include <iostream>
#include <string_view>
#include <vector>

namespace {
constexpr std::string_view kAppTitle =
    "Post-Earthquake Multi-Agency Emergency Relief Logistics Hub (ERL-HUB)";
constexpr std::string_view kVersion = "v0.4.0-unit3";
}  // namespace

int main() {
    using namespace ReliefOps::Inventory;
    using namespace ReliefOps::Logistics;

    std::cout << "====================================================================\n";
    std::cout << "  " << kAppTitle << "\n";
    std::cout << "  Build: " << kVersion << " | Standard: C++17\n";
    std::cout << "====================================================================\n\n";

    // --- Unit III: Inheritance, Containership, Diamond Resolution & Runtime Polymorphism ---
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

    const double missionDistKm = 95.0;
    const bool roadDamaged = true;
    const bool flooded = true;

    std::cout << "[Unit III - Dynamic Route Evaluation] Distance=" << missionDistKm
              << " km | RoadDamaged=YES | Flooded=YES\n";
    for (const ReliefVehicle* vehicle : fleet) {
        vehicle->printDispatchSummary();
        const bool viable = vehicle->evaluateRoute(missionDistKm, roadDamaged, flooded);
        std::cout << "    -> Route Viable: " << (viable ? "APPROVED" : "BLOCKED") << "\n";
    }

    std::cout << "\n[Unit III - Polymorphic Fleet Deallocation (Virtual Destructors)]\n";
    for (ReliefVehicle* vehicle : fleet) {
        delete vehicle;
    }
    fleet.clear();

    return 0;
}
