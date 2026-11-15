
#include "afrm/fuel_status.h"

#include <cmath>
#include <algorithm>

namespace afrm {

    std::optional<double> calculateCautionThreshold(
        double totalRequiredFuelKg,
        const FuelPolicy& policy)
    {
        // Reject invalid fuel requirements and policy parameters.
        if (!std::isfinite(totalRequiredFuelKg) ||
            totalRequiredFuelKg < 0.0 ||
            !std::isfinite(policy.cautionThresholdKg) ||
            policy.cautionThresholdKg < 0.0 ||
            !std::isfinite(policy.cautionFraction) ||
            policy.cautionFraction < 0.0) {
            return std::nullopt;
        }

        // Calculate the percentage-based caution allowance.
        const double percentageThreshold =
            totalRequiredFuelKg * policy.cautionFraction;

        // Reject arithmetic overflow.
        if (!std::isfinite(percentageThreshold)) {
            return std::nullopt;
        }

        // Apply the greater of the minimum and percentage threshold.
        return std::max(
            policy.cautionThresholdKg,
            percentageThreshold
        );
    }

    std::optional<FuelStatus> classifyFuelStatus(
        double fuelMarginKg,
        double cautionThresholdKg)
    {
        // Reject invalid numerical values
        if (!std::isfinite(fuelMarginKg) ||
            !std::isfinite(cautionThresholdKg) ||
            cautionThresholdKg < 0.0) {
            return std::nullopt;
        }

        // Insufficient fuel
        if (fuelMarginKg < 0.0) {
            return FuelStatus::Insufficient;
        }

        // Caution: requirement met but limited margin
        if (fuelMarginKg < cautionThresholdKg) {
            return FuelStatus::Caution;
        }

        // Sufficient fuel
        return FuelStatus::Sufficient;
    }

    std::string_view fuelStatusToString(
        FuelStatus status)
    {
        switch (status) {
        case FuelStatus::Insufficient:
            return "INSUFFICIENT";

        case FuelStatus::Caution:
            return "CAUTION";

        case FuelStatus::Sufficient:
            return "SUFFICIENT";
        }

        return "UNKNOWN";
    }

} // namespace afrm
