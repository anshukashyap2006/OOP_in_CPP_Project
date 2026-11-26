#ifndef ERL_HUB_RELIEF_VEHICLES_H
#define ERL_HUB_RELIEF_VEHICLES_H

#include "VehicleComponents.h"

#include <string>

namespace ReliefOps {
namespace Logistics {

// Abstract base class for heterogeneous relief transport units.
class ReliefVehicle {
protected:
    std::string callSign_;
    double fuelLiters_{0.0};
    double maxRangeKm_{0.0};
    GPSBeacon gpsBeacon_;  // Containership (composition)

public:
    ReliefVehicle(std::string callSign,
                  double fuelLiters,
                  double maxRangeKm,
                  GPSBeacon beacon);

    virtual ~ReliefVehicle();

    const std::string& getCallSign() const noexcept { return callSign_; }
    double getFuelLiters() const noexcept { return fuelLiters_; }
    double getMaxRangeKm() const noexcept { return maxRangeKm_; }
    const GPSBeacon& getGPSBeacon() const noexcept { return gpsBeacon_; }

    // Pure virtual methods for runtime polymorphism.
    virtual std::string getVehicleType() const = 0;
    virtual bool evaluateRoute(double distanceKm, bool roadDamaged, bool flooded) const = 0;
    virtual void printDispatchSummary() const;
};

// Virtual inheritance on GroundConvoy & AmphibiousCraft prevents the diamond ambiguity.
class AerialTransport : virtual public ReliefVehicle {
protected:
    double maxAltitudeMeters_{0.0};

public:
    AerialTransport(std::string callSign,
                    double fuelLiters,
                    double maxRangeKm,
                    GPSBeacon beacon,
                    double maxAltitudeMeters);
    ~AerialTransport() override;

    std::string getVehicleType() const override { return "AerialTransport"; }
    bool evaluateRoute(double distanceKm, bool roadDamaged, bool flooded) const override;
};

class GroundConvoy : virtual public ReliefVehicle {
protected:
    bool allTerrain4x4_{true};

public:
    GroundConvoy(std::string callSign,
                 double fuelLiters,
                 double maxRangeKm,
                 GPSBeacon beacon,
                 bool allTerrain4x4);
    ~GroundConvoy() override;

    std::string getVehicleType() const override { return "GroundConvoy"; }
    bool evaluateRoute(double distanceKm, bool roadDamaged, bool flooded) const override;
};

class AmphibiousCraft : virtual public ReliefVehicle {
protected:
    double maxWaveHeightMeters_{1.5};

public:
    AmphibiousCraft(std::string callSign,
                    double fuelLiters,
                    double maxRangeKm,
                    GPSBeacon beacon,
                    double maxWaveHeightMeters);
    ~AmphibiousCraft() override;

    std::string getVehicleType() const override { return "AmphibiousCraft"; }
    bool evaluateRoute(double distanceKm, bool roadDamaged, bool flooded) const override;
};

// Hybrid vehicle resolving diamond inheritance via virtual base class ReliefVehicle,
// and composing EmergencyLifeSupportUnit via containership.
class AmphibiousMedicalUnit : public GroundConvoy, public AmphibiousCraft {
private:
    EmergencyLifeSupportUnit lifeSupport_;

public:
    AmphibiousMedicalUnit(std::string callSign,
                          double fuelLiters,
                          double maxRangeKm,
                          GPSBeacon beacon,
                          bool allTerrain4x4,
                          double maxWaveHeightMeters,
                          EmergencyLifeSupportUnit lifeSupport);
    ~AmphibiousMedicalUnit() override;

    const EmergencyLifeSupportUnit& getLifeSupport() const noexcept { return lifeSupport_; }

    std::string getVehicleType() const override { return "AmphibiousMedicalUnit"; }
    bool evaluateRoute(double distanceKm, bool roadDamaged, bool flooded) const override;
    void printDispatchSummary() const override;
};

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERL_HUB_RELIEF_VEHICLES_H
