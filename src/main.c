#include "main.h"
#include <stdio.h>
#include <stdlib.h>
#include "modulator/tone.h"
#include "utils/wave.h"

#define TONE_DURATION 1
#define SAMPLE_RATE 44100

int main()
{

    int num_samples = TONE_DURATION * SAMPLE_RATE * 2;
    short *buffer = (short *)malloc(num_samples * sizeof(short));
    printf("%lu", num_samples * sizeof(short));

    int tones[64] = {0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};
    int tones2[64] = {0, 0, 0, 0, 0, 1, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0};

    generate_tones(buffer, num_samples, tones);
    generate_tones(buffer + TONE_DURATION * SAMPLE_RATE, num_samples, tones2);

    // print the buffer pls
    for (int i = 0; i < num_samples; i++)
    {
        // printf("%d\n", buffer[i]);
    }

    write_wave(buffer, num_samples, "test.wav");

    printf("test\n");

    return 0;
}