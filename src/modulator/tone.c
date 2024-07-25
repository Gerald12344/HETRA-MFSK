#include <math.h>
#include <stdio.h>
#include "../settings.h"



// tones will look like this [0,0,0,1,1,1,0,0,0,1... (64 bits)] 1 mean play tone at that frequency
void generate_tones(short *buffer, int num_samples, int *tones)
{
    // coiunt number of 1s in tones
    int toneNum = 0;
    for (int i = 0; i < TONE_SIZE; i++)
    {
        if (tones[i] == 1)
        {
            toneNum++;
        }
    }

    for (int i = 0; i < num_samples; ++i)
    {
        double sample = 0.0;

        for (int j = 0; j < TONE_SIZE; ++j)
        {
            if (tones[j] == 1)
            {

                sample += ((AMPLITUDE / toneNum) * sin(2 * M_PI * tonesFreqs[j] * i / SAMPLE_RATE));
            }
        }

        buffer[i] = (short)(sample / 2);
    }
}