#include "LogisticsUtils.h"

#include <algorithm>
#include <iostream>
#include <utility>

namespace ReliefOps {
namespace Inventory {

TriageReserve::TriageReserve(std::string code, int traumaKits, bool locked)
    : reserveCode_(std::move(code)),
      emergencyTraumaKits_(std::max(0, traumaKits)),
      lockdownActive_(locked) {}

bool TriageReserve::requestStandardRelease(int units) {
    if (lockdownActive_ || units <= 0 || units > emergencyTraumaKits_) {
        return false;
    }
    emergencyTraumaKits_ -= units;
    return true;
}

StockRecord& updateStockInPlace(StockRecord& stock, int deltaUnits) {
    const int updated = stock.availableUnits + deltaUnits;
    stock.availableUnits = std::max(0, updated);
    return stock;
}

bool allocateSupply(StockRecord& stock, int requestedUnits, double maxVolumeM3) {
    if (requestedUnits <= 0 || requestedUnits > stock.availableUnits) {
        return false;
    }
    const double requiredVolume = static_cast<double>(requestedUnits) * stock.unitVolumeM3;
    if (requiredVolume > maxVolumeM3) {
        std::cout << "[Volume Allocation] Rejected '" << stock.itemName
                  << "': requires " << requiredVolume << " m^3 (limit " << maxVolumeM3 << " m^3)\n";
        return false;
    }

    updateStockInPlace(stock, -requestedUnits);
    std::cout << "[Volume Allocation] Allocated " << requestedUnits << " units of '"
              << stock.itemName << "' (" << requiredVolume << " m^3).\n";
    return true;
}

bool allocateSupply(StockRecord& stock,
                    int requestedUnits,
                    TriageLevel priority,
                    const std::string& medicalZoneCode) {
    if (requestedUnits <= 0 || stock.availableUnits <= 0) {
        return false;
    }

    // Critical triage can dispatch whatever is available if full request isn't met.
    int unitsToDispatch = requestedUnits;
    if (requestedUnits > stock.availableUnits) {
        if (priority == TriageLevel::Critical) {
            unitsToDispatch = stock.availableUnits;
        } else {
            return false;
        }
    }

    updateStockInPlace(stock, -unitsToDispatch);
    std::cout << "[Medical Triage Allocation] Zone " << medicalZoneCode
              << " | Priority=" << static_cast<int>(priority)
              << " | Dispatched " << unitsToDispatch << " units of '" << stock.itemName << "'.\n";
    return true;
}

}  // namespace Inventory

namespace Logistics {

Inventory::MissionParams& escalateMissionPriority(Inventory::MissionParams& mission,
                                                  int priorityBoost,
                                                  double extraRangeKm) {
    mission.priorityScore += std::max(0, priorityBoost);
    mission.distanceKm += std::max(0.0, extraRangeKm);
    return mission;
}

IncidentCommander::IncidentCommander(std::string commanderId, std::string agency)
    : commanderId_(std::move(commanderId)), agency_(std::move(agency)) {}

int IncidentCommander::inspectLockedReserve(const Inventory::TriageReserve& reserve) const noexcept {
    // Allowed because IncidentCommander is a friend of TriageReserve.
    return reserve.emergencyTraumaKits_;
}

bool IncidentCommander::overrideCriticalTriage(Inventory::TriageReserve& reserve,
                                               int unitsNeeded,
                                               const std::string& sectorName) const {
    if (unitsNeeded <= 0 || unitsNeeded > reserve.emergencyTraumaKits_) {
        std::cout << "[Commander Override] Failed for " << sectorName
                  << ": insufficient reserve kits.\n";
        return false;
    }

    reserve.lockdownActive_ = false;
    reserve.emergencyTraumaKits_ -= unitsNeeded;
    std::cout << "[Commander Override] " << commanderId_ << " (" << agency_
              << ") released " << unitsNeeded << " trauma kits to " << sectorName
              << ". Remaining reserve: " << reserve.emergencyTraumaKits_ << "\n";
    return true;
}

}  // namespace Logistics
}  // namespace ReliefOps
