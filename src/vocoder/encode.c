#include <codec2/codec2.h>
#include <stdio.h>
#include <stdlib.h>
#include "../utils/wave.h"

int encodeFile(char *filename, char *output)
{
    int mode;
    void *codec2;
    FILE *fin;
    FILE *fout;
    short *buf;
    unsigned char *bits;
    int nsam, nbit, nbyte, gray, softdec, bitperchar;
    float *unpacked_bits_float;
    char *unpacked_bits_char;
    int bit, byte, i;
    int report_var = 0;
    int eq = 0;

    mode = CODEC2_MODE_2400;

    fin = fopen(filename, "rb");
    fout = fopen(output, "wb");

    codec2 = codec2_create(mode);
    nsam = codec2_samples_per_frame(codec2);
    nbit = codec2_bits_per_frame(codec2);
    buf = (short *)malloc(nsam * sizeof(short));
    nbyte = (nbit + 7) / 8;

    bits = (unsigned char *)malloc(nbyte * sizeof(char));
    unpacked_bits_float = (float *)malloc(nbit * sizeof(float));
    unpacked_bits_char = (char *)malloc(nbit * sizeof(char));

    gray = 1;
    softdec = 0;
    bitperchar = 0;

    codec2_set_natural_or_gray(codec2, gray);
    codec2_700c_eq(codec2, eq);

    // fprintf(stderr,"gray: %d softdec: %d\n", gray, softdec);

    while (fread(buf, sizeof(short), nsam, fin) == (size_t)nsam)
    {
        codec2_encode(codec2, bits, buf);

        if (softdec || bitperchar)
        {
            /* unpack bits, MSB first, send as soft decision float */

            bit = 7;
            byte = 0;
            for (i = 0; i < nbit; i++)
            {
                unpacked_bits_float[i] = 1.0 - 2.0 * ((bits[byte] >> bit) & 0x1);
                unpacked_bits_char[i] = (bits[byte] >> bit) & 0x1;
                bit--;
                if (bit < 0)
                {
                    bit = 7;
                    byte++;
                }
            }
            if (softdec)
            {
                fwrite(unpacked_bits_float, sizeof(float), nbit, fout);
            }
            if (bitperchar)
            {
                fwrite(unpacked_bits_char, sizeof(char), nbit, fout);
            }
        }
        else
            fwrite(bits, sizeof(char), nbyte, fout);

        // if this is in a pipeline, we probably don't want the usual
        // buffering to occur

        if (fout == stdout)
            fflush(stdout);
    }

    codec2_destroy(codec2);

    free(buf);
    free(bits);
    free(unpacked_bits_float);
    free(unpacked_bits_char);
    fclose(fin);
    fclose(fout);

    return 0;
}
