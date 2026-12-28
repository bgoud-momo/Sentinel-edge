from simulation import generate_signal
from signal_processing import calculate_rms
from calibration import calculate_baseline
from anomaly_detection import detect_anomaly
from diagnosis import diagnosis


# Configuration
NORMAL_AMPLITUDE = 0.5
FREQUENCY = 50
SAMPLING_FREQUENCY = 1000
DURATION = 1
CALIBRATION_COUNT = 10


def calibrate():
    rms_values = []

    for _ in range(CALIBRATION_COUNT):
        signal = generate_signal(
            NORMAL_AMPLITUDE,
            FREQUENCY,
            SAMPLING_FREQUENCY,
            DURATION
        )

        rms_values.append(calculate_rms(signal))

    return calculate_baseline(rms_values)


def monitor(amplitude, threshold):
    signal = generate_signal(
        amplitude,
        FREQUENCY,
        SAMPLING_FREQUENCY,
        DURATION
    )

    rms = calculate_rms(signal)
    is_anomaly = detect_anomaly(rms, threshold)

    print(f"RMS : {rms:.4f} g")
    print(f"Diagnostic : {diagnosis(is_anomaly)}")


def main():
    mean, std, threshold = calibrate()

    print("=== CALIBRATION ===")
    print(f"Moyenne : {mean:.4f} g")
    print(f"Écart type : {std:.4f} g")
    print(f"Seuil : {threshold:.4f} g")

    print("\n=== SIGNAL NORMAL ===")
    monitor(0.5, threshold)

    print("\n=== SIGNAL ANORMAL ===")
    monitor(1.0, threshold)

    print("\n=== SIGNAL NORMAL ===")
    monitor(0.5, threshold)


if __name__ == "__main__":
    main()