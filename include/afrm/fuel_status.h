
#pragma once

#include <optional>
#include <string_view>
#include "afrm/flight_data.h"

namespace afrm {

    enum class FuelStatus {
        Insufficient,
        Caution,
        Sufficient
    };

    std::optional<double> calculateCautionThreshold(
        double totalRequiredFuelKg,
        const FuelPolicy& policy
    );

    std::optional<FuelStatus> classifyFuelStatus(
        double fuelMarginKg,
        double cautionThresholdKg
    );

    std::string_view fuelStatusToString(
        FuelStatus status
    );

} // namespace afrm
