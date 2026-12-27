import numpy as np

def calculate_rms(acc):
    acc_square = np.square(acc)
    acc_mean =np.mean(acc_square)
    rms = np.sqrt(acc_mean)
    return rms 