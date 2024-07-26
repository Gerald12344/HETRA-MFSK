#include <codec2/codec2.h>
#include <stdio.h>
#include <stdlib.h>
#include "../utils/wave.h"

#define NONE 0          /* no bit errors                          */
#define UNIFORM 1       /* random bit errors                      */
#define TWO_STATE 2     /* Two state error model                  */
#define UNIFORM_RANGE 3 /* random bit errors over a certain range */

int decodeFile(char *input, char *output)
{
    int mode = 0;
    void *codec2;
    FILE *fin;
    FILE *fout;
    FILE *fber = NULL;
    short *buf;
    unsigned char *bits;
    float *softdec_bits;
    char *bitperchar_bits;
    int nsam, nbit, nbyte, i, byte, bits_proc, bit_errors, error_mode;
    int nstart_bit, nend_bit, bit_rate;
    int state, next_state;
    float ber, r, burst_length, burst_period, burst_timer, ber_est;
    unsigned char mask;
    int natural, softdec, bit, ret, bitperchar;

    int report_energy;
    FILE *f_ratek = NULL;
    float *user_ratek;
    int K;

    char *opt_string = "h:";

    fin = fopen(input, "rb");
    fout = fopen(output, "wb");

    mode = CODEC2_MODE_2400;
    bit_rate = atoi("2400");

    error_mode = NONE;
    ber = 0.0;
    burst_length = burst_period = 0.0;
    burst_timer = 0.0;
    natural = softdec = bitperchar = 0;
    report_energy = 0;

    codec2 = codec2_create(mode);

    nsam = codec2_samples_per_frame(codec2);
    nbit = codec2_bits_per_frame(codec2);
    buf = (short *)malloc(nsam * sizeof(short));
    nbyte = (nbit + 7) / 8;
    bits = (unsigned char *)malloc(nbyte * sizeof(char));
    softdec_bits = (float *)malloc(nbit * sizeof(float));
    bitperchar_bits = (char *)malloc(nbit * sizeof(char));
    bit_errors = bits_proc = 0;
    nstart_bit = 0;
    nend_bit = nbit - 1;

    codec2_set_natural_or_gray(codec2, !natural);
    // printf("%d %d\n", nstart_bit, nend_bit);

    // fprintf(stderr, "softdec: %d natural: %d\n", softdec, natural);
    if (softdec)
    {
        ret = (fread(softdec_bits, sizeof(float), nbit, fin) == (size_t)nbit);
    }
    if (bitperchar)
    {
        ret = (fread(bitperchar_bits, sizeof(char), nbit, fin) == (size_t)nbit);
    }
    if (!softdec && !bitperchar)
    {
        ret = (fread(bits, sizeof(char), nbyte, fin) == (size_t)nbyte);
    }

    while (ret)
    {
        // apply bit errors, MSB of byte 0 is bit 0 in frame, only works in packed
        // mode

        if ((error_mode == UNIFORM) || (error_mode == UNIFORM_RANGE))
        {

            for (i = nstart_bit; i < nend_bit + 1; i++)
            {
                r = (float)rand() / RAND_MAX;
                if (r < ber)
                {
                    byte = i / 8;
                    // printf("nbyte %d nbit %d i %d byte %d bits[%d] 0x%0x ", nbyte,
                    // nbit, i, byte, byte, bits[byte]);
                    mask = 1 << (7 - i + byte * 8);
                    bits[byte] ^= mask;
                    // printf("shift: %d mask: 0x%0x bits[%d] 0x%0x\n", 7 - i + byte*8,
                    // mask, byte, bits[byte] );
                    bit_errors++;
                }
                bits_proc++;
            }
        }

        if (error_mode == TWO_STATE)
        {

            burst_timer += (float)nbit / bit_rate;
            fprintf(stderr, "burst_timer: %f  state: %d\n", burst_timer, state);

            next_state = state;
            switch (state)
            {
            case 0:

                /* clear channel state - no bit errors */

                if (burst_timer > (burst_period - burst_length))
                    next_state = 1;
                break;

            case 1:

                /* burst error state - 50% bit error rate */

                for (i = nstart_bit; i < nend_bit + 1; i++)
                {
                    r = (float)rand() / RAND_MAX;
                    if (r < 0.5)
                    {
                        byte = i / 8;
                        bits[byte] ^= 1 << (7 - i + byte * 8);
                        bit_errors++;
                    }
                    bits_proc++;
                }

                if (burst_timer > burst_period)
                {
                    burst_timer = 0.0;
                    next_state = 0;
                }
                break;
            }

            state = next_state;
        }

        if (fber != NULL)
        {
            if (fread(&ber_est, sizeof(float), 1, fber) != 1)
            {
                fprintf(stderr, "ran out of BER estimates!\n");
                exit(1);
            }
            // fprintf(stderr, "ber_est: %f\n", ber_est);
        }
        else
            ber_est = 0.0;

        if (softdec)
        {
            /* pack bits, MSB received first  */

            bit = 7;
            byte = 0;
            memset(bits, 0, nbyte);
            for (i = 0; i < nbit; i++)
            {
                bits[byte] |= ((softdec_bits[i] < 0.0) << bit);
                bit--;
                if (bit < 0)
                {
                    bit = 7;
                    byte++;
                }
            }
            codec2_set_softdec(codec2, softdec_bits);
        }

        if (bitperchar)
        {
            /* pack bits, MSB received first  */

            bit = 7;
            byte = 0;
            memset(bits, 0, nbyte);
            for (i = 0; i < nbit; i++)
            {
                bits[byte] |= bitperchar_bits[i] << bit;
                bit--;
                if (bit < 0)
                {
                    bit = 7;
                    byte++;
                }
            }
        }

        if (report_energy)
            fprintf(stderr, "Energy: %1.3f\n", codec2_get_energy(codec2, bits));

        if (f_ratek != NULL)
            ret = fread(user_ratek, sizeof(float), K, f_ratek);

        codec2_decode_ber(codec2, buf, bits, ber_est);
        fwrite(buf, sizeof(short), nsam, fout);

        // if this is in a pipeline, we probably don't want the usual
        // buffering to occur

        if (fout == stdout)
            fflush(stdout);

        if (softdec)
        {
            ret = (fread(softdec_bits, sizeof(float), nbit, fin) == (size_t)nbit);
        }
        if (bitperchar)
        {
            ret = (fread(bitperchar_bits, sizeof(char), nbit, fin) == (size_t)nbit);
        }
        if (!softdec && !bitperchar)
        {
            ret = (fread(bits, sizeof(char), nbyte, fin) == (size_t)nbyte);
        }
    }

    if (error_mode)
        fprintf(stderr, "actual BER: %1.3f\n", (float)bit_errors / bits_proc);

    codec2_destroy(codec2);

    free(buf);
    free(bits);
    free(softdec_bits);
    free(bitperchar_bits);
    fclose(fin);
    fclose(fout);
    if (fber != NULL)
    {
        fclose(fber);
    }

    return 0;
}
