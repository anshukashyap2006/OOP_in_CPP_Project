#ifndef ERL_HUB_PRIORITY_DISPATCH_H
#define ERL_HUB_PRIORITY_DISPATCH_H

#include "ReliefCargo.h"

#include <algorithm>
#include <iomanip>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace ReliefOps {
namespace Logistics {

// Custom Functor for sorting urgent medical/relief cargo (higher priority first).
struct UrgentMedicalComparator {
    bool operator()(const Inventory::ReliefCargo& a,
                    const Inventory::ReliefCargo& b) const noexcept {
        if (a.getPriorityLevel() != b.getPriorityLevel()) {
            return a.getPriorityLevel() > b.getPriorityLevel();
        }
        return a.getTotalWeightKg() > b.getTotalWeightKg();
    }
};

// Generic template class for priority-ordered dispatch queues.
template <typename T, typename Compare = std::less<T>>
class PriorityDispatchQueue {
private:
    std::vector<T> items_;
    Compare comp_;

public:
    PriorityDispatchQueue() = default;
    explicit PriorityDispatchQueue(Compare comp) : comp_(std::move(comp)) {}

    void push(const T& item) {
        items_.push_back(item);
        std::sort(items_.begin(), items_.end(), comp_);
    }

    bool empty() const noexcept { return items_.empty(); }
    std::size_t size() const noexcept { return items_.size(); }

    const T& top() const {
        if (items_.empty()) {
            throw std::out_of_range("PriorityDispatchQueue is empty.");
        }
        return items_.front();
    }

    T pop() {
        if (items_.empty()) {
            throw std::out_of_range("PriorityDispatchQueue is empty.");
        }
        T frontItem = std::move(items_.front());
        items_.erase(items_.begin());
        return frontItem;
    }

    const std::vector<T>& getItems() const noexcept { return items_; }
};

// User-defined I/O manipulators for tabular manifest printing.
inline std::ostream& manifestRule(std::ostream& os) {
    os << "+------------+------------------------+----------+------------+----------+\n";
    return os;
}

inline std::ostream& manifestHeader(std::ostream& os) {
    os << manifestRule
       << "| " << std::left << std::setw(10) << "Cargo ID"
       << " | " << std::left << std::setw(22) << "Item Name"
       << " | " << std::right << std::setw(8) << "Quantity"
       << " | " << std::right << std::setw(10) << "Total (kg)"
       << " | " << std::right << std::setw(8) << "Priority"
       << " |\n"
       << manifestRule;
    return os;
}

inline void printCargoTableRow(std::ostream& os, const Inventory::ReliefCargo& cargo) {
    os << "| " << std::left << std::setw(10) << cargo.getCargoId()
       << " | " << std::left << std::setw(22) << cargo.getItemName()
       << " | " << std::right << std::setw(8) << cargo.getQuantity()
       << " | " << std::right << std::setw(10) << std::fixed << std::setprecision(2)
       << cargo.getTotalWeightKg()
       << " | " << std::right << std::setw(8) << cargo.getPriorityLevel()
       << " |\n";
}

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERL_HUB_PRIORITY_DISPATCH_H
