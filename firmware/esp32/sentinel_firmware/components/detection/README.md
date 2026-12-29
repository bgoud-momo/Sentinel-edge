# Sentinel Edge — M3: Signal Processing & Anomaly Detection

> Embedded equipment condition monitoring | ESP32 · C++ · ESP-IDF · FreeRTOS

## Overview

M3 is the signal-processing and decision-making component of Sentinel Edge, a team project designed to monitor the condition of electrical and mechanical equipment using vibration, temperature and current measurements.

The module extracts statistical features, establishes a reference baseline during normal operation and evaluates deviations from that baseline locally on the ESP32. It reports individual indicator states and an overall machine state without requiring cloud inference.

**Status:** Core algorithms implemented; latest build, unit tests and hardware integration not yet confirmed. This version detects deviations from normal operation; it does not predict remaining useful life.

## Software architecture

```mermaid
flowchart TD
    A[Sensor acquisition - M1/M2] --> B[SensorSample window]
    B --> C[SignalProcessor]
    C --> D[SignalFeatures]
    D --> E[Calibration]
    E --> F[Reference baseline]
    D --> G[AnomalyDetector]
    F --> G
    G --> H[DetectionResult]
    H --> I[Local alert - M2]
    H --> J[Dashboard - M4]
```

The acquisition and output paths are intended integration interfaces, not functionality implemented by M3. Detection must only run after successful calibration.

### Class diagram

```mermaid
classDiagram
    class SensorSample {
        +uint64_t timestamp
        +float ax
        +float ay
        +float az
        +float temperature
        +float current
    }
    class SignalFeatures {
        +float vibrationRMS
        +float meanTemperature
        +float meanCurrent
    }
    class SignalProcessor {
        +calculateMean(values, size)$ float
        +calculateRMS(values, size)$ float
        +calculateVariance(values, size)$ float
        +process(samples, size)$ SignalFeatures
    }
    class Calibration {
        -SignalFeatures baseline
        -SignalFeatures accumulatedFeatures
        -size_t sampleCount
        -size_t requiredSamples
        -bool calibrated
        +calibrate(features) void
        +getBaseline() SignalFeatures
        +isCalibrated() bool
        +reset() void
    }
    class AnomalyDetector {
        -float warningThreshold
        -float criticalThreshold
        -DetectionResult result
        -calculateDeviation(value, baseline)$ float
        -classify(deviation) MachineState
        -evaluateIndicator(value, baseline) IndicatorResult
        +detect(features, baseline) DetectionResult
        +getState() MachineState
        +getResult() DetectionResult
    }
    class IndicatorResult {
        +float deviation
        +MachineState state
    }
    class DetectionResult {
        +IndicatorResult vibration
        +IndicatorResult temperature
        +IndicatorResult current
        +MachineState globalState
    }
    class MachineState {
        <<enumeration>>
        NORMAL
        ANORMAL
        CRITIQUE
    }
    SignalProcessor ..> SensorSample
    SignalProcessor ..> SignalFeatures
    Calibration *-- SignalFeatures : baseline and accumulator
    AnomalyDetector ..> SignalFeatures
    AnomalyDetector *-- DetectionResult
    DetectionResult *-- "3" IndicatorResult
    DetectionResult ..> MachineState
    IndicatorResult ..> MachineState
```

## Project structure

```text
firmware/esp32/sentinel_firmware/
├── CMakeLists.txt
├── main/
│   ├── CMakeLists.txt
│   └── main.cpp
├── components/
│   └── detection/
│       ├── CMakeLists.txt
│       ├── SignalProcessor.cpp
│       ├── Calibration.cpp
│       ├── AnomalyDetector.cpp
│       ├── README.md
│       └── include/
│           ├── SensorSample.hpp
│           ├── SignalFeatures.hpp
│           ├── SignalProcessor.hpp
│           ├── Calibration.hpp
│           ├── AnomalyDetector.hpp
│           ├── MachineState.hpp
│           ├── IndicatorResult.hpp
│           └── DetectionResult.hpp
├── diagram.json
└── wokwi.toml
```

## 1. Sensor data and signal processing

`SensorSample` represents one sample. `SignalFeatures` represents the statistical summary of a window of samples.

| Input | Intended unit |
|---|---|
| Timestamp | ms since startup |
| Acceleration (ax, ay, az) | g |
| Temperature | °C |
| Current | A |

Units and synchronization must be confirmed with the acquisition team. The current processor assumes valid, synchronized sample fields.

For a window of N values, the implemented statistical operations are:

- Arithmetic mean: $\\mu = \\frac{1}{N}\\sum_{i=1}^{N}x_i$
- RMS: $\\mathrm{RMS} = \\sqrt{\\frac{1}{N}\\sum_{i=1}^{N}x_i^2}$
- Population variance: $\\sigma^2 = \\frac{1}{N}\\sum_{i=1}^{N}(x_i-\\mu)^2$

The vibration feature is the centered three-axis RMS:

$$V_{RMS}=\\sqrt{\\sigma_x^2+\\sigma_y^2+\\sigma_z^2}$$

Subtracting each axis mean removes constant offsets, including the static gravity component for a fixed orientation. It does not compensate for changing orientation or isolate specific vibration frequencies.

Temperature and current features are their arithmetic means. Generic C++ templates and pointers to data members allow statistical functions to access fields of `SensorSample` without allocating temporary arrays.

**Complexity:** O(N) processing time and O(1) auxiliary memory, excluding the input sample buffer. The current implementation makes multiple passes through the window for readability and reuse.

## 2. Calibration

`Calibration` accumulates feature windows collected during normal operation and computes a baseline for each indicator:

$$B_j=\\frac{1}{K}\\sum_{k=1}^{K}F_{j,k}$$

Here K is the configured number of calibration windows, not the number of raw samples.

- Each call to `calibrate()` contributes one feature window.
- Once K windows have been accumulated, the baseline is finalized.
- Further calibration calls are ignored until `reset()` is called.
- `reset()` clears accumulated data and calibration state while preserving the configured window count.
- The caller must check `isCalibrated()` before using the baseline.

The intended configuration is 60 windows of one second each (60 seconds), subject to confirmation of the firmware scheduling and sampling contract.

## 3. Anomaly detection

The current detector computes an absolute relative deviation for each indicator:

$$d_j=\\frac{|F_j-B_j|}{|B_j|}$$

A provisional numerical tolerance of `1e-6f` avoids division by a near-zero baseline. Near-identical values return zero; other deviations from a near-zero baseline return positive infinity.

### Current classification rules

| State | Rule with default thresholds |
|---|---|
| `NORMAL` | d < 0.20 |
| `ANORMAL` | 0.20 ≤ d < 0.50 |
| `CRITIQUE` | d ≥ 0.50 |

Thresholds are configurable through the constructor. Invalid threshold configurations currently fall back to 0.20 and 0.50. These values are provisional engineering defaults, not validated industrial limits.

`evaluateIndicator()` encapsulates deviation calculation and classification. `detect()` evaluates vibration, temperature and current independently and returns a `DetectionResult` containing all three results and the most severe state.

The global state uses `std::max` and requires the enumeration to preserve the severity ordering `NORMAL < ANORMAL < CRITIQUE`.

### Illustrative result (not a measured test)

| Indicator | Baseline | Current feature | Deviation | State |
|---|---:|---:|---:|---|
| Vibration | 0.20 g | 0.36 g | 80% | CRITIQUE |
| Temperature | 30 °C | 33 °C | 10% | NORMAL |
| Current | 0.50 A | 0.65 A | 30% | ANORMAL |

Overall state: `CRITIQUE`.

## Engineering decisions

- Separate signal processing, calibration and classification responsibilities.
- Use value types and const references to avoid unnecessary ownership and dynamic allocation.
- Keep stateless statistical utilities static; retain calibration and detection state in their respective objects.
- Reuse indicator evaluation logic rather than duplicate it for each sensor.
- Keep individual indicator results available for diagnostics and dashboard integration.
- Use ESP-IDF components and CMake to isolate the detection module from hardware-specific acquisition code.

## Build

Prerequisites: ESP-IDF configured for the team's ESP32 target, with its development environment activated.

From the repository root:

```bash
cd firmware/esp32/sentinel_firmware
idf.py build
```

Alternatively, use **ESP-IDF: Build Project** in VS Code. A successful build is not a substitute for algorithm tests. The repository includes Wokwi configuration for simulation; the full detection pipeline has not yet been validated in simulation.

## Roadmap

- [x] Sensor and feature data structures
- [x] Mean, RMS and variance algorithms
- [x] Three-axis centered vibration RMS
- [x] Baseline calibration and reset
- [x] Configurable common thresholds and per-indicator results
- [x] Global severity aggregation and indicator evaluation refactoring
- [ ] Sensor-specific thresholds (absolute temperature delta and appropriate vibration/current metrics)
- [ ] Temporal persistence and alert transition policy
- [ ] Explicit invalid-data, sensor-fault and uncalibrated states
- [ ] Confirm latest build and implement unit tests
- [ ] Validate simulated and physical sensor measurements
- [ ] Integrate acquisition, local alerts and dashboard interfaces

### Known limitations and integration requirements

The current version must not be used as a safety controller. NaN or other invalid inputs are not reliably distinguished from normal operation. Empty sample windows currently produce zero-valued features; callers must prevent these from entering calibration or detection. Relative temperature deviation in Celsius is provisional and should be replaced with an absolute temperature difference. The intended sampling rates are vibration 200 Hz, temperature 1 Hz and current 10 Hz; the acquisition team and M3 must agree on buffering, timestamps and validity before integration. Shared state requires synchronization if accessed concurrently by multiple FreeRTOS tasks.

Planned tests include constant and varying signals, empty windows, calibration completion and reset, threshold boundaries, multiple simultaneous anomalies, near-zero baselines and invalid sensor data. Hardware tests will also require a mechanically coupled accelerometer and appropriate motor electrical protection.

Future extensions may include FFT-based frequency features and TinyML-based anomaly detection. These are not part of the implemented version.

## Contribution scope

This document covers the M3 signal-processing and anomaly-detection contribution. Hardware design, acquisition scheduling, communications, dashboard development and system-level validation are coordinated with the other Sentinel Edge team members.
