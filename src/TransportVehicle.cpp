#include "TransportVehicle.h"

#include <algorithm>
#include <utility>

namespace ReliefOps {
namespace Logistics {

int TransportVehicle::totalOperationalVehicles_ = 0;

TransportVehicle::TransportVehicle(std::string vehicleId,
                                   std::string agency,
                                   double maxPayloadKg,
                                   std::size_t initialCapacity)
    : vehicleId_(std::move(vehicleId)),
      agency_(std::move(agency)),
      maxPayloadKg_(std::max(0.0, maxPayloadKg)),
      manifest_(nullptr),
      manifestCount_(0),
      manifestCapacity_(std::max<std::size_t>(1, initialCapacity)) {
    manifest_ = new Inventory::ReliefCargo[manifestCapacity_];
    ++totalOperationalVehicles_;
}

TransportVehicle::TransportVehicle(const TransportVehicle& other)
    : vehicleId_(other.vehicleId_ + "_COPY"),
      agency_(other.agency_),
      maxPayloadKg_(other.maxPayloadKg_),
      manifest_(new Inventory::ReliefCargo[other.manifestCapacity_]),
      manifestCount_(other.manifestCount_),
      manifestCapacity_(other.manifestCapacity_) {
    for (std::size_t i = 0; i < manifestCount_; ++i) {
        manifest_[i] = other.manifest_[i];
    }
    ++totalOperationalVehicles_;
}

TransportVehicle& TransportVehicle::operator=(const TransportVehicle& other) {
    if (this == &other) {
        return *this;
    }

    auto* newManifest = new Inventory::ReliefCargo[other.manifestCapacity_];
    for (std::size_t i = 0; i < other.manifestCount_; ++i) {
        newManifest[i] = other.manifest_[i];
    }

    delete[] manifest_;
    vehicleId_ = other.vehicleId_;
    agency_ = other.agency_;
    maxPayloadKg_ = other.maxPayloadKg_;
    manifest_ = newManifest;
    manifestCount_ = other.manifestCount_;
    manifestCapacity_ = other.manifestCapacity_;
    return *this;
}

TransportVehicle::~TransportVehicle() {
    delete[] manifest_;
    manifest_ = nullptr;
    --totalOperationalVehicles_;
}

double TransportVehicle::getCurrentPayloadKg() const noexcept {
    double total = 0.0;
    for (std::size_t i = 0; i < manifestCount_; ++i) {
        total += manifest_[i].getTotalWeightKg();
    }
    return total;
}

bool TransportVehicle::containsCargo(const Inventory::ReliefCargo& cargo) const noexcept {
    for (std::size_t i = 0; i < manifestCount_; ++i) {
        if (manifest_[i] == cargo) {
            return true;
        }
    }
    return false;
}

bool TransportVehicle::addCargoToManifest(const Inventory::ReliefCargo& cargo) {
    if (cargo.getQuantity() <= 0) {
        return false;
    }

    if (getCurrentPayloadKg() + cargo.getTotalWeightKg() > maxPayloadKg_) {
        std::cout << "[Manifest " << vehicleId_ << "] Rejected " << cargo.getItemName()
                  << ": exceeds max payload (" << maxPayloadKg_ << " kg).\n";
        return false;
    }

    // Prevent duplicate cargo entry; merge quantity instead.
    for (std::size_t i = 0; i < manifestCount_; ++i) {
        if (manifest_[i] == cargo) {
            manifest_[i].addQuantity(cargo.getQuantity());
            return true;
        }
    }

    // Resize dynamic buffer if full.
    if (manifestCount_ == manifestCapacity_) {
        const std::size_t newCapacity = manifestCapacity_ * 2;
        auto* resized = new Inventory::ReliefCargo[newCapacity];
        for (std::size_t i = 0; i < manifestCount_; ++i) {
            resized[i] = manifest_[i];
        }
        delete[] manifest_;
        manifest_ = resized;
        manifestCapacity_ = newCapacity;
    }

    manifest_[manifestCount_++] = cargo;
    return true;
}

bool TransportVehicle::operator==(const TransportVehicle& other) const noexcept {
    if (manifestCount_ != other.manifestCount_) {
        return false;
    }
    for (std::size_t i = 0; i < manifestCount_; ++i) {
        if (!(manifest_[i] == other.manifest_[i]) ||
            manifest_[i].getQuantity() != other.manifest_[i].getQuantity()) {
            return false;
        }
    }
    return true;
}

std::ostream& operator<<(std::ostream& os, const TransportVehicle& vehicle) {
    os << "Vehicle [" << vehicle.vehicleId_ << "] (" << vehicle.agency_ << ") "
       << "Payload: " << vehicle.getCurrentPayloadKg() << "/" << vehicle.maxPayloadKg_
       << " kg | Manifest Items: " << vehicle.manifestCount_ << "\n";
    for (std::size_t i = 0; i < vehicle.manifestCount_; ++i) {
        os << "  * " << vehicle.manifest_[i] << "\n";
    }
    return os;
}

std::istream& operator>>(std::istream& is, TransportVehicle& vehicle) {
    // Reads a single cargo line from stream and appends to manifest.
    Inventory::ReliefCargo cargo;
    if (is >> cargo) {
        vehicle.addCargoToManifest(cargo);
    }
    return is;
}

}  // namespace Logistics
}  // namespace ReliefOps
