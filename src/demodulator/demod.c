#include <stdlib.h>
#include "FFT.h"
#include "../settings.h"
#include "../utils/wave.h"

int *demod(float *buffer, int num_samples, int toneCount)
{
    int *demodulated = malloc(toneCount * sizeof(int) * TONE_SIZE);
    for (int i = 0; i < toneCount; i++)
    {
        double time = (i * TONE_DURATION);
        int *tonesOut = get_frequencies_amplitude(buffer, num_samples, time, tonesFreqs, TONE_SIZE);
        for (int j = 0; j < TONE_SIZE; j++)
        {
            demodulated[i * TONE_SIZE + j] = tonesOut[j];
        }
    }
    return demodulated;
}

int *demodFile(char *filename)
{
    float *data;
    int num_samples2;

    // Read WAV file
    read_wav_file(filename, &data, &num_samples2);

    int *demodulated = demod(data, num_samples2, num_samples2 / (TONE_DURATION / SAMPLE_RATE));

    // loop through demod
    for (int i = 0; i < num_samples2 / (TONE_DURATION / SAMPLE_RATE); i++)
    {
        for (int j = 0; j < TONE_SIZE; j++)
        {
            printf("%d ", demodulated[i * TONE_SIZE + j]);
        }
        printf("\n");
    }

    return demodulated;
}