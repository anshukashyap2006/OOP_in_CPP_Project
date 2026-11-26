#ifndef ERL_HUB_TRANSPORT_VEHICLE_H
#define ERL_HUB_TRANSPORT_VEHICLE_H

#include "ReliefCargo.h"

#include <cstddef>
#include <iostream>
#include <string>

namespace ReliefOps {
namespace Logistics {

class TransportVehicle {
private:
    std::string vehicleId_;
    std::string agency_;
    double maxPayloadKg_{0.0};

    // Dynamic manifest buffer managed with explicit dynamic/copy constructors & destructor.
    Inventory::ReliefCargo* manifest_;
    std::size_t manifestCount_{0};
    std::size_t manifestCapacity_{0};

    static int totalOperationalVehicles_;

public:
    // Dynamic constructor
    explicit TransportVehicle(std::string vehicleId,
                              std::string agency,
                              double maxPayloadKg,
                              std::size_t initialCapacity = 4);

    // Deep copy constructor
    TransportVehicle(const TransportVehicle& other);

    // Copy assignment operator (copy-and-swap / safe deep copy)
    TransportVehicle& operator=(const TransportVehicle& other);

    // Explicit destructor
    ~TransportVehicle();

    const std::string& getVehicleId() const noexcept { return vehicleId_; }
    const std::string& getAgency() const noexcept { return agency_; }
    double getMaxPayloadKg() const noexcept { return maxPayloadKg_; }
    std::size_t getManifestCount() const noexcept { return manifestCount_; }
    std::size_t getManifestCapacity() const noexcept { return manifestCapacity_; }

    double getCurrentPayloadKg() const noexcept;
    bool addCargoToManifest(const Inventory::ReliefCargo& cargo);
    bool containsCargo(const Inventory::ReliefCargo& cargo) const noexcept;

    static int getTotalOperationalVehicles() noexcept { return totalOperationalVehicles_; }

    // Verifies manifest identity and duplicate-manifest equivalence.
    bool operator==(const TransportVehicle& other) const noexcept;

    friend std::ostream& operator<<(std::ostream& os, const TransportVehicle& vehicle);
    friend std::istream& operator>>(std::istream& is, TransportVehicle& vehicle);
};

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERL_HUB_TRANSPORT_VEHICLE_H
