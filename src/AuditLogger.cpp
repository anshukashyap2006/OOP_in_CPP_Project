#include "AuditLogger.h"

#include <algorithm>
#include <cstring>
#include <filesystem>
#include <fstream>
#include <iostream>

namespace ReliefOps {
namespace Logistics {

namespace {
template <std::size_t N>
void copyToFixedBuffer(char (&dest)[N], const std::string& src) {
    std::memset(dest, 0, N);
    const std::size_t len = std::min(src.size(), N - 1);
    std::memcpy(dest, src.data(), len);
}
}  // namespace

TransitAuditRecord AuditLogger::makeRecord(const std::string& vehicleId,
                                           const std::string& sectorCode,
                                           const std::string& cargoId,
                                           int quantity,
                                           double payloadKg,
                                           int priority,
                                           bool success) {
    TransitAuditRecord rec{};
    copyToFixedBuffer(rec.vehicleId, vehicleId);
    copyToFixedBuffer(rec.sectorCode, sectorCode);
    copyToFixedBuffer(rec.cargoId, cargoId);
    rec.quantity = quantity;
    rec.payloadKg = payloadKg;
    rec.priority = priority;
    rec.dispatchSuccess = success;
    return rec;
}

bool AuditLogger::saveRecordsAtomic(const std::string& targetPath,
                                    const std::vector<TransitAuditRecord>& records) {
    namespace fs = std::filesystem;

    const fs::path target(targetPath);
    if (target.has_parent_path()) {
        std::error_code ec;
        fs::create_directories(target.parent_path(), ec);
    }

    const fs::path tempPath = targetPath + ".tmp";
    std::fstream out(tempPath, std::ios::binary | std::ios::out | std::ios::trunc);
    if (!out.is_open()) {
        std::cerr << "[AuditLogger] Failed to open temp file: " << tempPath << "\n";
        return false;
    }

    const std::uint64_t count = records.size();
    out.write(reinterpret_cast<const char*>(&count), sizeof(count));
    if (count > 0) {
        out.write(reinterpret_cast<const char*>(records.data()),
                  static_cast<std::streamsize>(count * sizeof(TransitAuditRecord)));
    }
    out.flush();

    const bool writeOk = !out.fail();
    out.close();

    if (!writeOk) {
        std::error_code ec;
        fs::remove(tempPath, ec);
        return false;
    }

    std::error_code ec;
    fs::rename(tempPath, target, ec);
    if (ec) {
        std::cerr << "[AuditLogger] Atomic rename failed: " << ec.message() << "\n";
        fs::remove(tempPath, ec);
        return false;
    }
    return true;
}

std::vector<TransitAuditRecord> AuditLogger::loadRecords(const std::string& targetPath) {
    std::vector<TransitAuditRecord> records;
    std::fstream in(targetPath, std::ios::binary | std::ios::in);
    if (!in.is_open()) {
        return records;
    }

    std::uint64_t count = 0;
    in.read(reinterpret_cast<char*>(&count), sizeof(count));
    if (!in || count == 0) {
        return records;
    }

    records.resize(static_cast<std::size_t>(count));
    in.read(reinterpret_cast<char*>(records.data()),
            static_cast<std::streamsize>(count * sizeof(TransitAuditRecord)));
    if (!in) {
        records.clear();
    }
    return records;
}

}  // namespace Logistics
}  // namespace ReliefOps
