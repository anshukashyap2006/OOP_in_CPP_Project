#ifndef ERL_HUB_AUDIT_LOGGER_H
#define ERL_HUB_AUDIT_LOGGER_H

#include <cstdint>
#include <string>
#include <vector>

namespace ReliefOps {
namespace Logistics {

// Fixed-layout binary record for safe std::fstream serialization.
struct TransitAuditRecord {
    char vehicleId[24]{};
    char sectorCode[24]{};
    char cargoId[16]{};
    std::int32_t quantity{0};
    double payloadKg{0.0};
    std::int32_t priority{1};
    bool dispatchSuccess{false};
};

class AuditLogger {
public:
    static TransitAuditRecord makeRecord(const std::string& vehicleId,
                                         const std::string& sectorCode,
                                         const std::string& cargoId,
                                         int quantity,
                                         double payloadKg,
                                         int priority,
                                         bool success);

    // Writes to a temporary file first, then atomically renames to targetPath.
    static bool saveRecordsAtomic(const std::string& targetPath,
                                  const std::vector<TransitAuditRecord>& records);

    // Restores binary audit records from disk.
    static std::vector<TransitAuditRecord> loadRecords(const std::string& targetPath);
};

}  // namespace Logistics
}  // namespace ReliefOps

#endif  // ERL_HUB_AUDIT_LOGGER_H
