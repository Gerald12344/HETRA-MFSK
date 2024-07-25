#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h> // Required for memcpy

#pragma pack(push, 1) // Ensure proper alignment
typedef struct
{
    char chunkID[4];
    uint32_t chunkSize;
    char format[4];
    char subchunk1ID[4];
    uint32_t subchunk1Size;
    uint16_t audioFormat;
    uint16_t numChannels;
    uint32_t sampleRate;
    uint32_t byteRate;
    uint16_t blockAlign;
    uint16_t bitsPerSample;
    char subchunk2ID[4];
    uint32_t subchunk2Size;
} WAVHeader2;
#pragma pack(pop)

int runcompress()
{

    FILE *inputFile = fopen("segments/incoming/1721941308.wav", "rb");
    if (!inputFile)
    {
        perror("Error opening input file");
        return 1;
    }

    // Read WAV header
    WAVHeader2 header;
    fread(&header, sizeof(header), 1, inputFile);

    // Check for valid WAV format
    if (header.audioFormat != 1 || header.bitsPerSample != 8)
    {
        fprintf(stderr, "Unsupported WAV format. Only 8-bit PCM WAV files are supported.\n");
        fclose(inputFile);
        return 1;
    }

    // Read audio data
    size_t dataSize = header.subchunk2Size;
    uint8_t *audioData = (uint8_t *)malloc(dataSize);
    if (!audioData)
    {
        perror("Error allocating memory");
        fclose(inputFile);
        return 1;
    }
    fread(audioData, 1, dataSize, inputFile);
    fclose(inputFile);

    // Simple compression: here we just truncate data to fit 9600 bps constraint
    // Assuming 8 bits per sample and a 4800 symbols per second (baud) rate
    // We will output 1 bit per symbol (8 bits per byte, simplified example)
    size_t outputSize = (dataSize * 1) / 8; // Simplified compression
    FILE *outputFile = fopen("out.bin", "wb");
    if (!outputFile)
    {
        perror("Error opening output file");
        free(audioData);
        return 1;
    }

    fwrite(audioData, 1, outputSize, outputFile);

    // Clean up
    fclose(outputFile);
    free(audioData);

    printf("Conversion complete. Output written to bin!");

    return 0;
}

int rundecompress()
{

    // Command line arguments for WAV file parameters
    int sampleRate = 8000;
    int numChannels = 1;
    int bitsPerSample = 8;

    FILE *inputFile = fopen("out.bin", "rb");
    if (!inputFile)
    {
        perror("Error opening input file");
        return 1;
    }

    // Read compressed binary data
    fseek(inputFile, 0, SEEK_END);
    long dataSize = ftell(inputFile);
    fseek(inputFile, 0, SEEK_SET);

    uint8_t *compressedData = (uint8_t *)malloc(dataSize);
    if (!compressedData)
    {
        perror("Error allocating memory");
        fclose(inputFile);
        return 1;
    }
    fread(compressedData, 1, dataSize, inputFile);
    fclose(inputFile);

    // Assuming no compression, just copy the data
    // In practice, you should decompress the data as needed
    size_t audioDataSize = dataSize;
    uint8_t *audioData = (uint8_t *)malloc(audioDataSize);
    if (!audioData)
    {
        perror("Error allocating memory");
        free(compressedData);
        return 1;
    }
    memcpy(audioData, compressedData, audioDataSize);
    free(compressedData);

    // Create WAV header
    WAVHeader2 header = {
        .chunkID = "RIFF",
        .chunkSize = sizeof(WAVHeader2) - 8 + audioDataSize,
        .format = "WAVE",
        .subchunk1ID = "fmt ",
        .subchunk1Size = 16,
        .audioFormat = 1, // PCM
        .numChannels = numChannels,
        .sampleRate = sampleRate,
        .byteRate = sampleRate * numChannels * (bitsPerSample / 8),
        .blockAlign = numChannels * (bitsPerSample / 8),
        .bitsPerSample = bitsPerSample,
        .subchunk2ID = "data",
        .subchunk2Size = audioDataSize};

    FILE *outputFile = fopen("done.wav", "wb");
    if (!outputFile)
    {
        perror("Error opening output file");
        free(audioData);
        return 1;
    }

    // Write WAV header
    fwrite(&header, sizeof(header), 1, outputFile);

    // Write audio data
    fwrite(audioData, 1, audioDataSize, outputFile);

    // Clean up
    fclose(outputFile);
    free(audioData);

    printf("Conversion complete. Output written to test\n");

    return 0;
}