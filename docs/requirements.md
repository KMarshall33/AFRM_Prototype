
# AFRM Requirements and Traceability

## Project Scope

Educational Aircraft Fuel and Range Management prototype
using synthetic flight data. Not intended for operational use.

## Functional Requirements

| ID | Requirement | Implementation | Verification |
|---|---|---|---|
| FR01 | Load simulated flights | csv_loader.cpp | afrm_csv_parser |
| FR02 | Validate input values | validation.cpp | afrm_input_validation |
| FR03 | Calculate duration | fuel_calculator.cpp | afrm_fuel_calculations |
| FR04 | Calculate trip fuel | fuel_calculator.cpp | afrm_fuel_calculations |
| FR05 | Calculate contingency | fuel_calculator.cpp | afrm_fuel_calculations |
| FR06 | Calculate required fuel | fuel_calculator.cpp | afrm_fuel_calculations |
| FR07 | Calculate fuel margin | fuel_calculator.cpp | afrm_fuel_calculations |
| FR08 | Classify fuel status using the effective caution threshold | fuel_status.cpp | afrm_fuel_status, afrm_threshold_characterisation |
| FR09 | Calculate planning range | fuel_calculator.cpp | afrm_fuel_calculations |
| FR10 | Display fuel results, effective caution threshold and errors | main.cpp | afrm_threshold_characterisation, end-to-end checks |
| FR11 | Calculate the effective caution threshold using the greater of the configured minimum and the configured fraction of required fuel | fuel_status.cpp | afrm_fuel_status, afrm_threshold_characterisation |

## Agreed Simulation Assumptions

- Contingency: 10% of trip fuel
- Reserve: 200 kg
- Minimum caution threshold: 50 kg
- Dynamic caution fraction: 10% of total required fuel
- Effective caution threshold: max(50 kg, 10% of total required fuel)
- The dynamic caution fraction is independent of the 10% trip-fuel contingency.
- Constant groundspeed and fuel-burn rate
- Simulated inputs only
- No operational aviation use

## Classification Criteria

- Margin below 0 kg: INSUFFICIENT
- Margin from 0 kg to below the effective caution threshold: CAUTION
- Margin at or above the effective caution threshold: SUFFICIENT

These are fictional simulation criteria and not operational aviation fuel requirements.

## Known Limitations

- Simplified fuel-consumption model
- Fixed-format CSV parser
- No real-time aircraft data
- No aircraft-specific performance modelling
- No certification or operational assurance

- Displayed numerical values are rounded to two decimal
  places, while classification uses internal floating-point
  precision. This may obscure differences close to
  classification boundaries.

- A calculation failure in a later flight may occur after
  earlier flight results have been displayed.

- The dynamic caution threshold uses fictional policy
  parameters that have not been validated against
  aircraft-specific operational requirements.