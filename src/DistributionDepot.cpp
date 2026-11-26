#include "DistributionDepot.h"

#include <utility>

namespace ReliefOps {
namespace Inventory {

int DistributionDepot::activeDepotCount_ = 0;
double DistributionDepot::totalDispatchedMetricTons_ = 0.0;

DistributionDepot::DistributionDepot(std::string depotId, std::string location)
    : depotId_(std::move(depotId)), location_(std::move(location)) {
    ++activeDepotCount_;
}

DistributionDepot::~DistributionDepot() {
    --activeDepotCount_;
}

int DistributionDepot::findCargoIndex(const std::string& cargoId) const noexcept {
    for (std::size_t i = 0; i < stockList_.size(); ++i) {
        if (stockList_[i].getCargoId() == cargoId) {
            return static_cast<int>(i);
        }
    }
    return -1;
}

bool DistributionDepot::hasDuplicateCargo(const ReliefCargo& cargo) const noexcept {
    for (const auto& item : stockList_) {
        if (item == cargo) {
            return true;
        }
    }
    return false;
}

DistributionDepot& DistributionDepot::operator+=(const ReliefCargo& incoming) {
    if (incoming.getQuantity() <= 0) {
        return *this;
    }

    for (auto& item : stockList_) {
        if (item == incoming) {
            item.addQuantity(incoming.getQuantity());
            return *this;
        }
    }
    stockList_.push_back(incoming);
    return *this;
}

DistributionDepot& DistributionDepot::operator-=(const ReliefCargo& outgoing) {
    if (outgoing.getQuantity() <= 0) {
        return *this;
    }

    for (auto& item : stockList_) {
        if (item == outgoing) {
            if (item.deductQuantity(outgoing.getQuantity())) {
                totalDispatchedMetricTons_ += outgoing.getTotalMetricTons();
            } else {
                std::cout << "[Depot " << depotId_ << "] Insufficient stock for "
                          << outgoing.getItemName() << "\n";
            }
            return *this;
        }
    }

    std::cout << "[Depot " << depotId_ << "] Cargo " << outgoing.getCargoId()
              << " not found for deduction.\n";
    return *this;
}

std::ostream& operator<<(std::ostream& os, const DistributionDepot& depot) {
    os << "Depot [" << depot.depotId_ << "] @ " << depot.location_
       << " (Items: " << depot.stockList_.size() << ")\n";
    for (const auto& item : depot.stockList_) {
        os << "  - " << item << "\n";
    }
    return os;
}

}  // namespace Inventory
}  // namespace ReliefOps
