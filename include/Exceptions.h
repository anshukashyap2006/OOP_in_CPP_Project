#ifndef ERL_HUB_EXCEPTIONS_H
#define ERL_HUB_EXCEPTIONS_H

#include <exception>
#include <sstream>
#include <string>

namespace ReliefOps {

class LogisticsException : public std::exception {
protected:
    std::string message_;

public:
    explicit LogisticsException(std::string message) : message_(std::move(message)) {}
    const char* what() const noexcept override { return message_.c_str(); }
};

class CargoOverweightException : public LogisticsException {
public:
    CargoOverweightException(const std::string& vehicleId,
                             double attemptedKg,
                             double maxKg)
        : LogisticsException(buildMessage(vehicleId, attemptedKg, maxKg)) {}

private:
    static std::string buildMessage(const std::string& vehicleId,
                                    double attemptedKg,
                                    double maxKg) {
        std::ostringstream oss;
        oss << "CargoOverweightException [" << vehicleId << "]: attempted "
            << attemptedKg << " kg exceeds limit of " << maxKg << " kg.";
        return oss.str();
    }
};

class FuelDepletionException : public LogisticsException {
public:
    FuelDepletionException(const std::string& vehicleId,
                           double availableLiters,
                           double requiredLiters)
        : LogisticsException(buildMessage(vehicleId, availableLiters, requiredLiters)) {}

private:
    static std::string buildMessage(const std::string& vehicleId,
                                    double availableLiters,
                                    double requiredLiters) {
        std::ostringstream oss;
        oss << "FuelDepletionException [" << vehicleId << "]: available "
            << availableLiters << " L is below required " << requiredLiters << " L.";
        return oss.str();
    }
};

class DamagedCorridorException : public LogisticsException {
public:
    DamagedCorridorException(const std::string& sectorCode, const std::string& reason)
        : LogisticsException("DamagedCorridorException [" + sectorCode + "]: " + reason) {}
};

}  // namespace ReliefOps

#endif  // ERL_HUB_EXCEPTIONS_H
