#pragma once

// Audio Settings
#define SAMPLE_RATE 44100
#define BITS_PER_SAMPLE 16
#define NUM_CHANNELS 1

// Tone settings
#define TONE_DURATION 0.01
#define AMPLITUDE 32767
#define TONE_SIZE 64

// FFT Settings
#define WINDOW_SIZE 450   // Size of the FFT window
#define SAMPLE_RATE 44100 // Sample rate of the WAV file
#define SNR 1             // Signal-to-Noise Ratio threshold for detecting tones
#define PAD_SIZE 2048     // Size of zero padding

// Packet Settings
#define FRAMES_PER_BUFFER 1024
#define packetsize 50

// Temp Recorder
#define NUM_SECONDS 5
#define NUM_SAMPLES (NUM_SECONDS * SAMPLE_RATE)

#define SAMPLE_RATE_SMALL 8000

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

// Define the WAV header structure
typedef struct
{
    unsigned int chunkID; // "RIFF" in ASCII
    unsigned int chunkSize;
    unsigned int format;      // "WAVE" in ASCII
    unsigned int subchunk1ID; // "fmt " in ASCII
    unsigned int subchunk1Size;
    unsigned short audioFormat;
    unsigned short numChannels;
    unsigned int sampleRate;
    unsigned int byteRate;
    unsigned short blockAlign;
    unsigned short bitsPerSample;
    unsigned int subchunk2ID; // "data" in ASCII
    unsigned int subchunk2Size;
} WavHeaders;