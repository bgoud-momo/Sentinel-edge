import numpy

def calculate_baseline (rms_values):
    meanRmsValues = numpy.mean(rms_values);
    stdRmsValues = numpy.std(rms_values, ddof=1);
    threshold = meanRmsValues + (3*stdRmsValues);
    return meanRmsValues, stdRmsValues,  threshold