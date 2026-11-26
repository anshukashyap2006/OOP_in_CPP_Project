#include "ReliefVehicles.h"

#include <iostream>
#include <utility>

namespace ReliefOps {
namespace Logistics {

ReliefVehicle::ReliefVehicle(std::string callSign,
                             double fuelLiters,
                             double maxRangeKm,
                             GPSBeacon beacon)
    : callSign_(std::move(callSign)),
      fuelLiters_(fuelLiters),
      maxRangeKm_(maxRangeKm),
      gpsBeacon_(std::move(beacon)) {}

ReliefVehicle::~ReliefVehicle() {
    std::cout << "  [~ReliefVehicle] Deallocated base unit: " << callSign_ << "\n";
}

void ReliefVehicle::printDispatchSummary() const {
    std::cout << "[" << getVehicleType() << "] " << callSign_
              << " | Fuel: " << fuelLiters_ << " L"
              << " | Range: " << maxRangeKm_ << " km"
              << " | " << gpsBeacon_.statusSummary() << "\n";
}

AerialTransport::AerialTransport(std::string callSign,
                                 double fuelLiters,
                                 double maxRangeKm,
                                 GPSBeacon beacon,
                                 double maxAltitudeMeters)
    : ReliefVehicle(std::move(callSign), fuelLiters, maxRangeKm, std::move(beacon)),
      maxAltitudeMeters_(maxAltitudeMeters) {}

AerialTransport::~AerialTransport() {
    std::cout << "  [~AerialTransport] Grounded & released: " << callSign_ << "\n";
}

bool AerialTransport::evaluateRoute(double distanceKm,
                                    bool /*roadDamaged*/,
                                    bool /*flooded*/) const {
    // Helicopters/quadcopters bypass ground damage and flooding if within range & fuel.
    return distanceKm <= maxRangeKm_ && fuelLiters_ >= distanceKm * 1.8;
}

GroundConvoy::GroundConvoy(std::string callSign,
                           double fuelLiters,
                           double maxRangeKm,
                           GPSBeacon beacon,
                           bool allTerrain4x4)
    : ReliefVehicle(std::move(callSign), fuelLiters, maxRangeKm, std::move(beacon)),
      allTerrain4x4_(allTerrain4x4) {}

GroundConvoy::~GroundConvoy() {
    std::cout << "  [~GroundConvoy] Stood down convoy: " << callSign_ << "\n";
}

bool GroundConvoy::evaluateRoute(double distanceKm, bool roadDamaged, bool flooded) const {
    if (flooded) {
        return false;  // Standard ground convoys cannot cross deep floodwater.
    }
    if (roadDamaged && !allTerrain4x4_) {
        return false;
    }
    return distanceKm <= maxRangeKm_ && fuelLiters_ >= distanceKm * 0.9;
}

AmphibiousCraft::AmphibiousCraft(std::string callSign,
                                 double fuelLiters,
                                 double maxRangeKm,
                                 GPSBeacon beacon,
                                 double maxWaveHeightMeters)
    : ReliefVehicle(std::move(callSign), fuelLiters, maxRangeKm, std::move(beacon)),
      maxWaveHeightMeters_(maxWaveHeightMeters) {}

AmphibiousCraft::~AmphibiousCraft() {
    std::cout << "  [~AmphibiousCraft] Docked & released: " << callSign_ << "\n";
}

bool AmphibiousCraft::evaluateRoute(double distanceKm, bool roadDamaged, bool flooded) const {
    // Amphibious boats excel in flooded zones; dry damaged roads slow them unless hybrid.
    if (!flooded && roadDamaged) {
        return false;
    }
    return distanceKm <= maxRangeKm_ && fuelLiters_ >= distanceKm * 1.2;
}

AmphibiousMedicalUnit::AmphibiousMedicalUnit(std::string callSign,
                                             double fuelLiters,
                                             double maxRangeKm,
                                             GPSBeacon beacon,
                                             bool allTerrain4x4,
                                             double maxWaveHeightMeters,
                                             EmergencyLifeSupportUnit lifeSupport)
    : ReliefVehicle(std::move(callSign), fuelLiters, maxRangeKm, std::move(beacon)),
      GroundConvoy(callSign, fuelLiters, maxRangeKm, beacon, allTerrain4x4),
      AmphibiousCraft(callSign, fuelLiters, maxRangeKm, beacon, maxWaveHeightMeters),
      lifeSupport_(std::move(lifeSupport)) {}

AmphibiousMedicalUnit::~AmphibiousMedicalUnit() {
    std::cout << "  [~AmphibiousMedicalUnit] Released hybrid medical unit: " << callSign_ << "\n";
}

bool AmphibiousMedicalUnit::evaluateRoute(double distanceKm, bool roadDamaged, bool flooded) const {
    if (!lifeSupport_.isReady()) {
        return false;
    }
    // Hybrid unit can handle both damaged roads (4x4) and flooded corridors.
    const bool terrainOk = (!roadDamaged || allTerrain4x4_) || flooded;
    return terrainOk && distanceKm <= maxRangeKm_ && fuelLiters_ >= distanceKm * 1.4;
}

void AmphibiousMedicalUnit::printDispatchSummary() const {
    ReliefVehicle::printDispatchSummary();
    std::cout << "    -> LifeSupport[" << lifeSupport_.getUnitId()
              << "] Beds: " << lifeSupport_.getTraumaBeds()
              << " | O2: " << lifeSupport_.getOxygenReservePct() << "%\n";
}

}  // namespace Logistics
}  // namespace ReliefOps
