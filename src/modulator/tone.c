#include <math.h>
#include <stdio.h>

#define TONE_SIZE 64

#define SAMPLE_RATE 88200
#define AMPLITUDE 32767

// 64 tones spaced equally from 1000 to 13000 Hz
int tonesFreqs[TONE_SIZE] = {
    200, 440, 680, 920, 1160, 1400, 1640, 1880,
    2120, 2360, 2600, 2840, 3080, 3320, 3560, 3800,
    4040, 4280, 4520, 4760, 5000, 5240, 5480, 5720,
    5960, 6200, 6440, 6680, 6920, 7160, 7400, 7640,
    7880, 8120, 8360, 8600, 8840, 9080, 9320, 9560,
    9800, 10040, 10280, 10520, 10760, 11000, 11240, 11480,
    11720, 11960, 12200, 12440, 12680, 12920, 13160, 13400,
    13640, 13880, 14120, 14360, 14600, 14840, 15080, 15320};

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