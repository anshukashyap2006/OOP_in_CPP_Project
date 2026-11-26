#ifndef ERL_HUB_DISTRIBUTION_DEPOT_H
#define ERL_HUB_DISTRIBUTION_DEPOT_H

#include "ReliefCargo.h"

#include <iostream>
#include <string>
#include <vector>

namespace ReliefOps {
namespace Inventory {

class DistributionDepot {
private:
    std::string depotId_;
    std::string location_;
    std::vector<ReliefCargo> stockList_;

    static int activeDepotCount_;
    static double totalDispatchedMetricTons_;

public:
    DistributionDepot(std::string depotId, std::string location);
    ~DistributionDepot();

    const std::string& getDepotId() const noexcept { return depotId_; }
    const std::string& getLocation() const noexcept { return location_; }
    const std::vector<ReliefCargo>& getStockList() const noexcept { return stockList_; }

    int findCargoIndex(const std::string& cargoId) const noexcept;
    bool hasDuplicateCargo(const ReliefCargo& cargo) const noexcept;

    // Static analytics across all depots.
    static int getActiveDepotCount() noexcept { return activeDepotCount_; }
    static double getTotalDispatchedMetricTons() noexcept { return totalDispatchedMetricTons_; }

    // Operator += restocks supplies at the depot.
    DistributionDepot& operator+=(const ReliefCargo& incoming);

    // Operator -= deducts cargo upon vehicle departure and updates static tonnage.
    DistributionDepot& operator-=(const ReliefCargo& outgoing);

    friend std::ostream& operator<<(std::ostream& os, const DistributionDepot& depot);
};

}  // namespace Inventory
}  // namespace ReliefOps

#endif  // ERL_HUB_DISTRIBUTION_DEPOT_H
