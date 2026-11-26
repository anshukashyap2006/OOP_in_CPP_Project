#ifndef ERL_HUB_VEHICLE_COMPONENTS_H
#define ERL_HUB_VEHICLE_COMPONENTS_H

#include <sstream>
#include <string>

namespace ReliefOps {
namespace Logistics {

// Composed inside ReliefVehicle (containership instead of deep inheritance).
class GPSBeacon {
private:
    std::string beaconId_;
    double latitude_{0.0};
    double longitude_{0.0};
    bool signalLocked_{true};

public:
    GPSBeacon() = default;
    GPSBeacon(std::string beaconId, double lat, double lon, bool locked = true)
        : beaconId_(std::move(beaconId)),
          latitude_(lat),
          longitude_(lon),
          signalLocked_(locked) {}

    void updatePosition(double lat, double lon) noexcept {
        latitude_ = lat;
        longitude_ = lon;
    }

    const std::string& getBeaconId() const noexcept { return beaconId_; }
    double getLatitude() const noexcept { return latitude_; }
    double getLongitude() const noexcept { return longitude_; }
    bool isSignalLocked() const noexcept { return signalLocked_; }

    std::string statusSummary() const {
        std::ostringstream oss;
        oss << "GPS[" << beaconId_ << " @ (" << latitude_ << ", " << longitude_
            << ") " << (signalLocked_ ? "LOCKED" : "NO-FIX") << "]";
        return oss.str();
    }
};

// Composed inside medical/rescue vehicles (containership).
class EmergencyLifeSupportUnit {
private:
    std::string unitId_;
    int traumaBeds_{0};
    double oxygenReservePct_{100.0};

public:
    EmergencyLifeSupportUnit() = default;
    EmergencyLifeSupportUnit(std::string unitId, int traumaBeds, double oxygenPct = 100.0)
        : unitId_(std::move(unitId)),
          traumaBeds_(traumaBeds < 0 ? 0 : traumaBeds),
          oxygenReservePct_(oxygenPct < 0.0 ? 0.0 : (oxygenPct > 100.0 ? 100.0 : oxygenPct)) {}

    const std::string& getUnitId() const noexcept { return unitId_; }
    int getTraumaBeds() const noexcept { return traumaBeds_; }
    double getOxygenReservePct() const noexcept { return oxygenReservePct_; }

    bool consumeOxygen(double pct) noexcept {
        if (pct <= 0.0 || pct > oxygenReservePct_) {
            return false;
        }
        oxygenReservePct_ -= pct;
        return true;
    }

    bool isReady() const noexcept {
        return traumaBeds_ > 0 && oxygenReservePct_ >= 20.0;
    }
};

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERL_HUB_VEHICLE_COMPONENTS_H
