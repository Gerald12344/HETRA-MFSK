#include <math.h>
#include <stdio.h>

#define TONE_SIZE 64
#define TONE_DURATION 1
#define SAMPLE_RATE 44100
#define AMPLITUDE 32767

// 64 tones spaced equally from 1000 to 13000 Hz
int tonesFreqs[TONE_SIZE] = {
    1000, 1190, 1380, 1571, 1761, 1952, 2142, 2333,
    2523, 2714, 2904, 3095, 3285, 3476, 3666, 3857,
    4047, 4238, 4428, 4619, 4809, 5000, 5190, 5381,
    5571, 5762, 5952, 6143, 6333, 6524, 6714, 6905,
    7095, 7286, 7476, 7667, 7857, 8048, 8238, 8429,
    8619, 8810, 9000, 9190, 9381, 9571, 9762, 9952,
    10143, 10333, 10524, 10714, 10905, 11095, 11286, 11476,
    11667, 11857, 12048, 12238, 12429, 12619, 12810, 13000};

// tones will look like this [0,0,0,1,1,1,0,0,0,1... (64 bits)] 1 mean play tone at that frequency
void generate_tones(short *buffer, int num_samples, int *tones)
{
    printf("\ntones %d\n", num_samples);
    for (int i = 0; i < num_samples; ++i)
    {
        double sample = 0.0;

        for (int j = 0; j < TONE_SIZE; ++j)
        {
            if (tones[j] == 1)
            {

                sample += (AMPLITUDE * sin(2 * M_PI * tonesFreqs[j] * i / SAMPLE_RATE));
            }
        }

        buffer[i] = (short)(sample / 2);
    }
}