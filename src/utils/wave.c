/*

    Expose some methods for easily working with wave files

*/
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define SAMPLE_RATE 44100
#define BITS_PER_SAMPLE 16
#define NUM_CHANNELS 1

// Write a wave file to disk
void write_wave_header(FILE *file, int sample_rate, int bits_per_sample, int num_channels, int num_samples)
{
    int byte_rate = sample_rate * num_channels * bits_per_sample / 8;
    int block_align = num_channels * bits_per_sample / 8;
    int data_chunk_size = num_samples * num_channels * bits_per_sample / 8;
    int file_size = 36 + data_chunk_size;

    // RIFF header
    fwrite("RIFF", 1, 4, file);
    fwrite(&file_size, 4, 1, file);
    fwrite("WAVE", 1, 4, file);

    // fmt subchunk
    fwrite("fmt ", 1, 4, file);
    int fmt_chunk_size = 16;
    fwrite(&fmt_chunk_size, 4, 1, file);
    short audio_format = 1;
    fwrite(&audio_format, 2, 1, file);
    fwrite(&num_channels, 2, 1, file);
    fwrite(&sample_rate, 4, 1, file);
    fwrite(&byte_rate, 4, 1, file);
    fwrite(&block_align, 2, 1, file);
    fwrite(&bits_per_sample, 2, 1, file);

    // data subchunk
    fwrite("data", 1, 4, file);
    fwrite(&data_chunk_size, 4, 1, file);
}

int write_wave(short *buffer, int bufferLength, char *filename)
{
    FILE *file = fopen(filename, "wb");
    if (!file)
    {
        fprintf(stderr, "Error: Unable to open file for writing.\n");
        return 1;
    }

    int num_samples = bufferLength;
    if (!buffer)
    {
        fprintf(stderr, "Error: Unable to allocate memory.\n");
        fclose(file);
        return 1;
    }

    write_wave_header(file, SAMPLE_RATE, BITS_PER_SAMPLE, NUM_CHANNELS, num_samples);
    fwrite(buffer, sizeof(short), num_samples, file);

    free(buffer);
    fclose(file);

    printf("Tone generated and saved as tone.wav\n");
    return 0;
}

// Read a wave file from disk
