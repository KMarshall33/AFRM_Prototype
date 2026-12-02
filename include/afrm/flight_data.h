
#pragma once

#include <string>

namespace afrm {

    struct FlightInput {
        std::string flightId;
        double distanceNm{};
        double groundSpeedKnots{};
        double fuelBurnKgPerHour{};
        double availableFuelKg{};
        double taxiFuelKg{};
    };

    struct FuelPolicy {
        double contingencyFraction{ 0.10 };
        double reserveFuelKg{ 200.0 };

        // Minimum caution threshold in kilograms.
        double cautionThresholdKg{ 50.0 };

        // Additional caution fraction of total required fuel.
        // Independent of the trip-fuel contingency fraction.
        double cautionFraction{ 0.10 };
    };

} // namespace afrm
