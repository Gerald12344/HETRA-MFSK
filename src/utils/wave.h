#include "wave.c"

int write_wave(short *buffer, int bufferLength, char *filename);
void read_wav_file(const char *filename, float **data, int *num_samples);