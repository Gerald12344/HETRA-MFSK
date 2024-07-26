#include "main.h"
#include "settings.h"
#include <sys/time.h>
#include <stdio.h>
#include <stdlib.h>
#include "recorder/record.h"
#include "vocoder/encode.h"
#include "vocoder/decode.h"

int recordSegment()
{
    // time ID
    struct timeval tv;
    gettimeofday(&tv, NULL);

    // Convert tv.tv_sec to a string
    char sec_str[20]; // assuming time_t is no larger than 64 bits, 20 chars is more than enough
    snprintf(sec_str, sizeof(sec_str), "%ld", tv.tv_sec);

    // Wav Seg
    // Allocate memory for chunkPath
    char *chunkPath = malloc(strlen("./segments/outgoing/wav") + strlen(sec_str) + strlen(".raw") + 1);
    if (chunkPath == NULL)
    {
        perror("Failed to allocate memory");
        return 1;
    }

    // Allocate memory for binPath
    char *binPath = malloc(strlen("./segments/outgoing/bin") + strlen(sec_str) + strlen(".bin") + 1);
    if (binPath == NULL)
    {
        perror("Failed to allocate memory");
        return 1;
    }

    // Build the chunkPath string
    strcpy(chunkPath, "./segments/outgoing/wav/");
    strcat(chunkPath, sec_str);
    strcat(chunkPath, ".raw");

    // Build the chunkPath string
    strcpy(binPath, "./segments/outgoing/bin/");
    strcat(binPath, sec_str);
    strcat(binPath, ".bin");

    record_audio_raw(chunkPath);

    encodeFile(chunkPath, binPath);
    // delete the wav file
    // remove(chunkPath);

    free(chunkPath);
    free(binPath);

    return 0;
}

int decodeSeg()
{
    // time ID
    struct timeval tv;
    gettimeofday(&tv, NULL);

    // Convert tv.tv_sec to a string
    char sec_str[20]; // assuming time_t is no larger than 64 bits, 20 chars is more than enough
    snprintf(sec_str, sizeof(sec_str), "%ld", tv.tv_sec);

    // Wav Seg
    // Allocate memory for chunkPath
    char *chunkPath = malloc(strlen("./segments/outgoing/bin") + strlen(sec_str) + strlen(".wav") + 1);
    if (chunkPath == NULL)
    {
        perror("Failed to allocate memory");
        return 1;
    }

    // Allocate memory for binPath
    char *binPath = malloc(strlen("./segments/outgoing/wav") + strlen(sec_str) + strlen(".wav") + 1);
    if (binPath == NULL)
    {
        perror("Failed to allocate memory");
        return 1;
    }

    // Build the chunkPath string
    strcpy(chunkPath, "./segments/incoming/wav/");
    strcat(chunkPath, sec_str);
    strcat(chunkPath, ".wav");

    // Build the chunkPath string
    strcpy(binPath, "./segments/incoming/bin/");
    strcat(binPath, sec_str);
    strcat(binPath, ".bin");

    decodeFile("./segments/incoming/bin/1722023882.bin", chunkPath);
    // delete the wav file
    // remove(chunkPath);

    free(chunkPath);
    free(binPath);
}

int main()
{

    // recordSegment();

    decodeSeg();

    return 0;
}