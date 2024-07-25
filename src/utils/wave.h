#pragma once

#include "wave.c"

int write_wave(short *buffer, int bufferLength, char *filename);
void read_wav_file(const char *filename, float **data, int *num_samples);
void convert_8bit_to_float(float *data_8bit, float **data_float, size_t num_samples);