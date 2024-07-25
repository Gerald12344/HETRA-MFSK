/*

    Expose some methods for easily working with wave files

*/
#include "../settings.h"
#include <math.h>
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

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
void read_wav_file(const char *filename, float **data, int *num_samples)
{
    FILE *file = fopen(filename, "rb");
    if (!file)
    {
        fprintf(stderr, "Failed to open WAV file\n");
        exit(1);
    }

    // Read and verify the WAV header
    char riff[4], fmt[4], data_chunk[4];
    fread(riff, 1, 4, file);

    if (strncmp(riff, "RIFF", 4) != 0)
    {
        fprintf(stderr, "Not a valid WAV file: missing 'RIFF'\n");
        fclose(file);
        exit(1);
    }

    uint32_t file_size;
    fread(&file_size, 4, 1, file);
    fseek(file, 4, SEEK_CUR); // Skip past the file size field

    fread(fmt, 1, 4, file);
    if (strncmp(fmt, "fmt ", 4) != 0)
    {
        fprintf(stderr, "Not a valid WAV file: missing 'fmt '\n");
        fclose(file);
        exit(1);
    }

    uint32_t fmt_chunk_size;
    fread(&fmt_chunk_size, 4, 1, file);

    // Read format details
    uint16_t audio_format, num_channels, bits_per_sample;
    uint32_t sample_rate, byte_rate, block_align;
    fread(&audio_format, 2, 1, file);
    fread(&num_channels, 2, 1, file);
    fread(&sample_rate, 4, 1, file);
    fread(&byte_rate, 4, 1, file);
    fread(&block_align, 2, 1, file);
    fread(&bits_per_sample, 2, 1, file);

    if (fmt_chunk_size > 16)
    {
        fseek(file, fmt_chunk_size - 16, SEEK_CUR); // Skip extra format data if present
    }

    fread(data_chunk, 1, 4, file);
    if (strncmp(data_chunk, "data", 4) != 0)
    {
        fprintf(stderr, "Not a valid WAV file: missing 'data'\n");
        fclose(file);
        exit(1);
    }

    uint32_t data_size;
    fread(&data_size, 4, 1, file);

    if (audio_format != 1 || num_channels != 1)
    {
        fprintf(stderr, "Unsupported WAV format\n");
        fclose(file);
        exit(1);
    }

    *num_samples = data_size / sizeof(int16_t);
    *data = (float *)malloc(*num_samples * sizeof(float));
    if (!*data)
    {
        fprintf(stderr, "Memory allocation failed\n");
        fclose(file);
        exit(1);
    }

    // Read the audio data
    int16_t *raw_data = (int16_t *)malloc(data_size);
    fread(raw_data, data_size, 1, file);
    fclose(file);

    // Convert 16-bit PCM data to float
    for (int i = 0; i < *num_samples; i++)
    {
        (*data)[i] = raw_data[i] / 32768.0f; // Convert to [-1.0, 1.0]
    }
    free(raw_data);
}
void convert_8bit_to_float(float *data_8bit, float **data_float, size_t num_samples)
{
    *data_float = (float *)malloc(num_samples * sizeof(float));
    if (*data_float == NULL)
    {
        // Handle memory allocation error
        fprintf(stderr, "Memory allocation failed\n");
        return;
    }

    for (size_t i = 0; i < num_samples; i++)
    {
        // Scale and convert 8-bit to float
        (*data_float)[i] = (data_8bit[i] - 128) / 128.0f; // Assuming 8-bit data is centered around 128
    }
}