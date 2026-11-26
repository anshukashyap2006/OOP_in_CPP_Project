#include "ReliefCargo.h"

#include <algorithm>
#include <iomanip>
#include <utility>

namespace ReliefOps {
namespace Inventory {

ReliefCargo::ReliefCargo(std::string cargoId,
                         std::string itemName,
                         int quantity,
                         double unitWeightKg,
                         int priorityLevel)
    : cargoId_(std::move(cargoId)),
      itemName_(std::move(itemName)),
      quantity_(std::max(0, quantity)),
      unitWeightKg_(std::max(0.0, unitWeightKg)),
      priorityLevel_(std::clamp(priorityLevel, 1, 3)) {}

void ReliefCargo::addQuantity(int delta) {
    if (delta > 0) {
        quantity_ += delta;
    }
}

bool ReliefCargo::deductQuantity(int delta) {
    if (delta <= 0 || delta > quantity_) {
        return false;
    }
    quantity_ -= delta;
    return true;
}

bool ReliefCargo::operator==(const ReliefCargo& other) const noexcept {
    return cargoId_ == other.cargoId_ && itemName_ == other.itemName_;
}

bool ReliefCargo::operator!=(const ReliefCargo& other) const noexcept {
    return !(*this == other);
}

std::ostream& operator<<(std::ostream& os, const ReliefCargo& cargo) {
    os << "[" << cargo.cargoId_ << "] " << cargo.itemName_
       << " | Qty: " << cargo.quantity_
       << " | UnitWt: " << std::fixed << std::setprecision(2) << cargo.unitWeightKg_ << " kg"
       << " | Total: " << cargo.getTotalWeightKg() << " kg"
       << " | Priority: " << cargo.priorityLevel_;
    return os;
}

std::istream& operator>>(std::istream& is, ReliefCargo& cargo) {
    // Expects whitespace-separated fields: cargoId itemName quantity unitWeightKg priorityLevel
    std::string id;
    std::string name;
    int qty = 0;
    double unitWt = 0.0;
    int prio = 1;

    if (is >> id >> name >> qty >> unitWt >> prio) {
        cargo = ReliefCargo(std::move(id), std::move(name), qty, unitWt, prio);
    }
    return is;
}

}  // namespace Inventory
}  // namespace ReliefOps
