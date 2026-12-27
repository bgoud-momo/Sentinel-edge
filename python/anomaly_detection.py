def detect_anomaly (rms_value, threshold):
    if(rms_value>threshold):
        return True
    return False
    