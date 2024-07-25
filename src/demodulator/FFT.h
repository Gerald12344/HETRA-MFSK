#pragma once

#include "FFT.c"

int *get_frequencies_amplitude(float *data, int num_samples, double time, int target_frequencies[], int num_targets);
