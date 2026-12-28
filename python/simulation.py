import numpy as np

def generate_signal(amplitude,frequency,sampling_frequency,duration):
    # Création de l'axe temporel
    t = np.linspace(0, duration,
                    sampling_frequency * duration,
                    endpoint=False)

    # Création du signal sinusoïdal
    signal = amplitude * np.sin(2 * np.pi * frequency * t)

    # Génération du bruit aléatoire
    noise = np.random.normal(0, 0.05, len(t))

    # Signal de vibration simulé
    vibration = signal + noise

    return vibration