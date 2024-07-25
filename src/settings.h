#pragma once

// Audio Settings
#define SAMPLE_RATE 44100
#define BITS_PER_SAMPLE 16
#define NUM_CHANNELS 1

// Tone settings
#define TONE_DURATION 0.005
#define AMPLITUDE 32767
// #define TONE_SIZE 128

#define TONE_SIZE 8

// FFT Settings
#define WINDOW_SIZE 470   // Size of the FFT window
#define SAMPLE_RATE 44100 // Sample rate of the WAV file
#define SAMPLE_RATE_SMALL 6000
#define SNR 9.475     // Signal-to-Noise Ratio threshold for detecting tones
#define PAD_SIZE 2048 // Size of zero padding

// Packet Settings
#define FRAMES_PER_BUFFER 1024
#define packetsize 50

// Temp Recorder
#define NUM_SECONDS 5
#define NUM_SAMPLES (NUM_SECONDS * SAMPLE_RATE)

int tonesFreqs[TONE_SIZE] = {
    2000, 2500, 3000, 3500, 4000, 4500, 5000, 5500};
/*
// 64 tones spaced equally from 1000 to 13000 Hz
int tonesFreqs[TONE_SIZE] = {
    200, 320, 440, 560, 680, 800, 920, 1040,
    1160, 1280, 1400, 1520, 1640, 1760, 1880, 2000,
    2120, 2240, 2360, 2480, 2600, 2720, 2840, 2960,
    3080, 3200, 3320, 3440, 3560, 3680, 3800, 3920,
    4040, 4160, 4280, 4400, 4520, 4640, 4760, 4880,
    5000, 5120, 5240, 5360, 5480, 5600, 5720, 5840,
    5960, 6080, 6200, 6320, 6440, 6560, 6680, 6800,
    6920, 7040, 7160, 7280, 7400, 7520, 7640, 7760,
    7880, 8000, 8120, 8240, 8360, 8480, 8600, 8720,
    8840, 8960, 9080, 9200, 9320, 9440, 9560, 9680,
    9800, 9920, 10040, 10160, 10280, 10400, 10520, 10640,
    10760, 10880, 11000, 11120, 11240, 11360, 11480, 11600,
    11720, 11840, 11960, 12080, 12200, 12320, 12440, 12560,
    12680, 12800, 12920, 13040, 13160, 13280, 13400, 13520,
    13640, 13760, 13880, 14000, 14120, 14240, 14360, 14480,
    14600, 14720, 14840, 14960, 15080, 15200, 15320, 15440};

    */