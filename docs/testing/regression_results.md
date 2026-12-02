# AFRM Assignment 2: Regression and Performance Results

**Change request:** CR-001  
**Original baseline:** `a2-baseline-v1.0.0`  
**Implementation commit:** `3255d2e9e22997843446dc2065e334918b2be8a6`  
**Tested branch:** `change/CR-001-dynamic-threshold`  
**Repository revision:** `fe4dce67c33912a396553f428480bafd154cffa7`  
**Build configuration:** x64-Debug  
**Execution date:** 2 December 2026

## 1. Automated Regression Testing

| CTest registration | Result |
|---|---|
| afrm_test_infrastructure | Pass |
| afrm_input_validation | Pass |
| afrm_fuel_calculations | Pass |
| afrm_fuel_status | Pass |
| afrm_csv_parser | Pass |
| afrm_csv_example | Pass |
| afrm_threshold_characterisation | Pass |

**Total:** 7 passed, 0 failed (100% pass rate).

The dynamic-threshold characterisation test verified the calculated fuel requirements, margins, effective caution thresholds and classifications across seven synthetic flight scenarios.

## 2. Before-and-After Behaviour

All numerical values are expressed in kilograms.

| Flight | Required fuel | Margin | Original threshold | Revised threshold | Original status | Revised status |
|---|---:|---:|---:|---:|---|---|
| A2-REF | 440 | 60 | 50 | 50 | SUFFICIENT | SUFFICIENT |
| A2-DYN-LOW | 550 | 54 | 50 | 55 | SUFFICIENT | CAUTION |
| A2-DYN-AT | 550 | 55 | 50 | 55 | SUFFICIENT | SUFFICIENT |
| A2-DYN-BELOW | 550 | 54.99 | 50 | 55 | SUFFICIENT | CAUTION |
| A2-CROSS | 501 | 50 | 50 | 50.10 | SUFFICIENT | CAUTION |
| A2-INSUF | 550 | -1 | 50 | 55 | INSUFFICIENT | INSUFFICIENT |
| A2-LARGE | 1100 | 80 | 50 | 110 | SUFFICIENT | CAUTION |

Four classifications changed as intended, while three remained unchanged. Required-fuel and fuel-margin calculations were preserved across all seven scenarios.

The revised application correctly classified a margin equal to the dynamic threshold as SUFFICIENT and retained the precedence of the INSUFFICIENT classification for negative margins.

## 3. Original Dataset Regression

Manual execution of `data/flights.csv` confirmed the following results:

| Flight | Margin (kg) | Effective threshold (kg) | Classification |
|---|---:|---:|---|
| AFRM-001 | 60 | 50 | SUFFICIENT |
| AFRM-002 | 50 | 50 | SUFFICIENT |
| AFRM-003 | 49 | 50 | CAUTION |
| AFRM-004 | 0 | 50 | CAUTION |
| AFRM-005 | -1 | 50 | INSUFFICIENT |
| AFRM-006 | 30 | 50 | CAUTION |

All six original classifications were preserved.

## 4. Negative Testing

The application was executed using `data/invalid_flights.csv`.

Observed output:

```
ERROR: CSV validation failed
Line 3: Groundspeed must be finite and greater than zero
Line 4: Invalid number in column groundspeed_knots
Exit code: 1
```

The dataset was correctly rejected without displaying flight assessments. This demonstrates preservation of the existing CSV validation and error-handling behaviour for the tested invalid inputs.

## 5. Performance Reassessment

The baseline benchmark was repeated using 5,000 synthetic flights, the x64-Debug configuration, one warm-up execution and five measured executions using PowerShell's System.Diagnostics.Stopwatch. Standard output was redirected to `$null`.

| Measurement | Original (ms) | Revised (ms) |
|---|---:|---:|
| Run 1 | 288.18 | 290.90 |
| Run 2 | 304.33 | 295.69 |
| Run 3 | 285.50 | 287.36 |
| Run 4 | 286.62 | 292.14 |
| Run 5 | 290.48 | 287.24 |
| Median | 288.18 | 290.90 |
| Mean | 291.02 | 290.67 |
| Minimum | 285.50 | 287.24 |
| Maximum | 304.33 | 295.69 |
| Range | 18.83 | 8.45 |

**Median difference:** +2.72 ms (+0.94%).

All revised measurements fell within the original observed timing range. The results do not demonstrate a material performance degradation under the tested conditions.

However, the limited sample size, Debug configuration and different measurement dates restrict the strength of this conclusion. The additional caution-threshold output also introduces formatting overhead, preventing the computational cost of the new algorithm from being isolated.

The modification retains linear processing complexity, O(n), because it introduces a fixed number of additional operations per flight record.

## 6. Verification Conclusion

The executed tests support the functional correctness of CR-001 against the revised requirements. The dynamic threshold produces the intended classification changes while preserving the tested fuel calculations, original dataset classifications and invalid-input handling.

The additional warning sensitivity is demonstrated against the fictional simulation policy. It does not establish improved operational aviation safety.

The modified implementation is suitable for progression to structured software review. Final acceptance remains subject to design consistency, review findings and configuration-control checks.