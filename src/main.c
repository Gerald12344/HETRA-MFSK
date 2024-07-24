#include "main.h"
#include <stdio.h>
#include <stdlib.h>
#include "modulator/tone.h"
#include "utils/wave.h"
#include "demodulator/FFT.h"

#define TONE_DURATION 0.01
#define SAMPLE_RATE 44100

int **randomList()
{
    // Dimensions
    int rows = 1000;
    int cols = 64;

    // Allocate memory for the 2D array
    int **randomList = malloc(rows * sizeof(int *));
    if (randomList == NULL)
    {
        perror("Failed to allocate memory for rows");
        return randomList;
    }

    for (int i = 0; i < rows; i++)
    {
        randomList[i] = malloc(cols * sizeof(int));
        if (randomList[i] == NULL)
        {
            perror("Failed to allocate memory for columns");
            // Free previously allocated memory
            for (int k = 0; k < i; k++)
            {
                free(randomList[k]);
            }
            free(randomList);
            return randomList;
        }
    }

    // Fill the array with random values (0 or 1)
    for (int i = 0; i < rows; i++)
    {
        for (int j = 0; j < cols; j++)
        {
            randomList[i][j] = rand() % 2;
        }
    }

    return randomList;
}

int main()
{

    int num_samples = 1050 * TONE_DURATION * SAMPLE_RATE;
    short *buffer = (short *)malloc(num_samples * sizeof(short));
    printf("%d", num_samples);

    int timeDuration = TONE_DURATION * SAMPLE_RATE;

    int **ptr = randomList();

    for (int i = 0; i < 1000; i++)
    {

        generate_tones(buffer + (timeDuration * i), timeDuration, ptr[i]);
    }

    char *filename = "test2.wav";
    write_wave(buffer, num_samples, filename);

    float *data;
    int num_samples2;

    // Read WAV file
    read_wav_file(filename, &data, &num_samples2);

    int errors = 0;
    int total = 0;
    // I wanna check if the demod matches the modulator
    for (int i = 0; i < 1000; i++)
    {
        double time = (i * TONE_DURATION);
        // printf("Time: %f\n", time);
        // printf("num: %d\n", i);
        int *tonesOut = get_frequencies_amplitude(data, num_samples2, time, tonesFreqs, TONE_SIZE);
        // Does it match input?

        // printed the first 5 of each
        /*
        for (int j = 0; j < 64; j++)
        {
            printf("%d ", tonesOut[j]);
        }
        printf("\n");
        for (int j = 0; j < 64; j++)
        {
            printf("%d ", ptr[i][j]);
        }

        for (int j = 0; j < TONE_SIZE; j++)
        {

            if (tonesOut[j] != ptr[i][j])
            {
                errors++;
            }
            total++;
        }*/
    }

    printf("\nErrors: %d\n", errors);
    printf("Total: %d\n", total);

    // Clean up
    free(data);

    return 0;
}