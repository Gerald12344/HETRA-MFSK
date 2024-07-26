#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <portaudio.h>
#include "../settings.h"

// WAV file header format
typedef struct
{
    char chunkId[4];
    int chunkSize;
    char format[4];
    char subchunk1Id[4];
    int subchunk1Size;
    short audioFormat;
    short numChannels;
    int sampleRate;
    int byteRate;
    short blockAlign;
    short bitsPerSample;
    char subchunk2Id[4];
    int subchunk2Size;
} WAVHeader;

void writeWAVHeader(FILE *file, int numSamples)
{
    WAVHeader header;
    strncpy(header.chunkId, "RIFF", 4);
    header.chunkSize = 36 + numSamples * NUM_CHANNELS * 2; // 2 bytes per sample for 16-bit audio
    strncpy(header.format, "WAVE", 4);
    strncpy(header.subchunk1Id, "fmt ", 4);
    header.subchunk1Size = 16;
    header.audioFormat = 1;
    header.numChannels = NUM_CHANNELS;
    header.sampleRate = SAMPLE_RATE_SMALL;
    header.byteRate = SAMPLE_RATE_SMALL * NUM_CHANNELS * 2; // 2 bytes per sample for 16-bit audio
    header.blockAlign = NUM_CHANNELS * 2;                   // 2 bytes per sample for 16-bit audio
    header.bitsPerSample = 16;
    strncpy(header.subchunk2Id, "data", 4);
    header.subchunk2Size = numSamples * NUM_CHANNELS * 2; // 2 bytes per sample for 16-bit audio

    fseek(file, 0, SEEK_SET); // Go to the start of the file
    fwrite(&header, sizeof(WAVHeader), 1, file);
}

static int recordCallback(const void *inputBuffer, void *outputBuffer, unsigned long framesPerBuffer,
                          const PaStreamCallbackTimeInfo *timeInfo, PaStreamCallbackFlags statusFlags, void *userData)
{
    FILE *file = (FILE *)userData;
    const short *input = (const short *)inputBuffer;                    // Cast inputBuffer to short for 16-bit audio
    fwrite(input, sizeof(short), framesPerBuffer * NUM_CHANNELS, file); // Write 16-bit audio data
    return paContinue;
}

int record_audio(const char *filename)
{
    PaError err;
    PaStream *stream;
    FILE *file;

    file = fopen(filename, "wb");
    if (!file)
    {
        fprintf(stderr, "Could not open file for writing\n");
        return 1;
    }

    // Initial WAV header with placeholder for size fields
    writeWAVHeader(file, 0);

    err = Pa_Initialize();
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, 0, paInt16, SAMPLE_RATE_SMALL, FRAMES_PER_BUFFER, recordCallback, file);
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    err = Pa_StartStream(stream);
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    printf("Recording for %d seconds...\n", NUM_SECONDS);
    Pa_Sleep(NUM_SECONDS * 1000);

    err = Pa_StopStream(stream);
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    err = Pa_CloseStream(stream);
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        return 1;
    }

    Pa_Terminate();

    // Go back and update the chunk sizes in the header
    fseek(file, 0, SEEK_SET);
    writeWAVHeader(file, SAMPLE_RATE_SMALL * NUM_CHANNELS * NUM_SECONDS);

    fclose(file);

    printf("Recording complete.\n");
    return 0;
}

int record_audio_raw(const char *filename)
{
    PaError err;
    PaStream *stream;
    FILE *file;

    file = fopen(filename, "wb");
    if (!file)
    {
        fprintf(stderr, "Could not open file for writing\n");
        return 1;
    }

    err = Pa_Initialize();
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        fclose(file);
        return 1;
    }

    err = Pa_OpenDefaultStream(&stream, NUM_CHANNELS, 0, paInt16, SAMPLE_RATE_SMALL, FRAMES_PER_BUFFER, recordCallback, file);
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        fclose(file);
        return 1;
    }

    err = Pa_StartStream(stream);
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        fclose(file);
        return 1;
    }

    printf("Recording for %d seconds...\n", NUM_SECONDS);
    Pa_Sleep(NUM_SECONDS * 1000);

    err = Pa_StopStream(stream);
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        fclose(file);
        return 1;
    }

    err = Pa_CloseStream(stream);
    if (err != paNoError)
    {
        fprintf(stderr, "PortAudio error: %s\n", Pa_GetErrorText(err));
        fclose(file);
        return 1;
    }

    Pa_Terminate();
    fclose(file);

    printf("Recording complete.\n");
    return 0;
}