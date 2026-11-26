#ifndef ERL_HUB_LOGISTICS_UTILS_H
#define ERL_HUB_LOGISTICS_UTILS_H

#include <cmath>
#include <string>

namespace ReliefOps {

namespace Logistics {
class IncidentCommander;  // Forward declaration for friend access
}  // namespace Logistics

namespace Inventory {

enum class TriageLevel {
    Routine = 1,
    Urgent = 2,
    Critical = 3
};

struct StockRecord {
    std::string itemName;
    int availableUnits{0};
    double unitWeightKg{0.0};
    double unitVolumeM3{0.0};
};

struct MissionParams {
    std::string missionId;
    double distanceKm{0.0};
    double maxPayloadKg{0.0};
    int priorityScore{1};
};

// Holds restricted emergency medical reserves; only IncidentCommander can override locks.
class TriageReserve {
private:
    std::string reserveCode_;
    int emergencyTraumaKits_;
    bool lockdownActive_;

public:
    TriageReserve(std::string code, int traumaKits, bool locked = true);

    const std::string& getReserveCode() const noexcept { return reserveCode_; }
    bool isLockdownActive() const noexcept { return lockdownActive_; }

    // Normal public request fails if lockdown is active.
    bool requestStandardRelease(int units);

    friend class ReliefOps::Logistics::IncidentCommander;
};

// Call-by-reference & return-by-reference: updates stock in place without copying.
StockRecord& updateStockInPlace(StockRecord& stock, int deltaUnits);

// Function overloading (1): volume-based general payload allocation.
bool allocateSupply(StockRecord& stock, int requestedUnits, double maxVolumeM3);

// Function overloading (2): priority emergency medical triage allocation.
bool allocateSupply(StockRecord& stock,
                    int requestedUnits,
                    TriageLevel priority,
                    const std::string& medicalZoneCode);

}  // namespace Inventory

namespace Logistics {

// Inline utility methods for rapid distance and payload calculations.
inline double calculateGridDistanceKm(double x1, double y1, double x2, double y2) noexcept {
    const double dx = x2 - x1;
    const double dy = y2 - y1;
    return std::sqrt(dx * dx + dy * dy);
}

inline double calculatePayloadUtilization(double loadedKg, double maxCapacityKg) noexcept {
    if (maxCapacityKg <= 0.0) {
        return 0.0;
    }
    return (loadedKg / maxCapacityKg) * 100.0;
}

inline double estimateRequiredFuelLiters(double distanceKm, double litersPerKm) noexcept {
    if (distanceKm <= 0.0 || litersPerKm <= 0.0) {
        return 0.0;
    }
    return distanceKm * litersPerKm;
}

// Call-by-reference & return-by-reference: updates mission parameters in place.
Inventory::MissionParams& escalateMissionPriority(Inventory::MissionParams& mission,
                                                  int priorityBoost,
                                                  double extraRangeKm);

// Friend class that can bypass TriageReserve access barriers during critical overrides.
class IncidentCommander {
private:
    std::string commanderId_;
    std::string agency_;

public:
    IncidentCommander(std::string commanderId, std::string agency);

    const std::string& getCommanderId() const noexcept { return commanderId_; }
    const std::string& getAgency() const noexcept { return agency_; }

    int inspectLockedReserve(const Inventory::TriageReserve& reserve) const noexcept;
    bool overrideCriticalTriage(Inventory::TriageReserve& reserve,
                                int unitsNeeded,
                                const std::string& sectorName) const;
};

}  // namespace Logistics

}  // namespace ReliefOps

#endif  // ERL_HUB_LOGISTICS_UTILS_H
