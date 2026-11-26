#ifndef ERL_HUB_RELIEF_CARGO_H
#define ERL_HUB_RELIEF_CARGO_H

#include <iostream>
#include <string>

namespace ReliefOps {
namespace Inventory {

class ReliefCargo {
private:
    std::string cargoId_;
    std::string itemName_;
    int quantity_{0};
    double unitWeightKg_{0.0};
    int priorityLevel_{1};  // 1 = Routine, 2 = Urgent, 3 = Critical

public:
    ReliefCargo() = default;
    ReliefCargo(std::string cargoId,
                std::string itemName,
                int quantity,
                double unitWeightKg,
                int priorityLevel = 1);

    const std::string& getCargoId() const noexcept { return cargoId_; }
    const std::string& getItemName() const noexcept { return itemName_; }
    int getQuantity() const noexcept { return quantity_; }
    double getUnitWeightKg() const noexcept { return unitWeightKg_; }
    int getPriorityLevel() const noexcept { return priorityLevel_; }

    double getTotalWeightKg() const noexcept {
        return static_cast<double>(quantity_) * unitWeightKg_;
    }

    double getTotalMetricTons() const noexcept {
        return getTotalWeightKg() / 1000.0;
    }

    void addQuantity(int delta);
    bool deductQuantity(int delta);

    // Operator == verifies cargo identity / duplicate cargo.
    bool operator==(const ReliefCargo& other) const noexcept;
    bool operator!=(const ReliefCargo& other) const noexcept;

    // Stream insertion and extraction for standard I/O and serialization.
    friend std::ostream& operator<<(std::ostream& os, const ReliefCargo& cargo);
    friend std::istream& operator>>(std::istream& is, ReliefCargo& cargo);
};

}  // namespace Inventory
}  // namespace ReliefOps

#endif  // ERL_HUB_RELIEF_CARGO_H
