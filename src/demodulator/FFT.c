#include <fftw3.h>
#include <math.h>
#include <stdio.h>
#include <stdlib.h>

#define WINDOW_SIZE 450   // Size of the FFT window
#define SAMPLE_RATE 44100 // Sample rate of the WAV file
#define TONE_SIZE 64      // Number of target frequencies
#define SNR 1             // Signal-to-Noise Ratio threshold for detecting tones
#define PAD_SIZE 2048     // Size of zero padding

// Apply a window function to the data
void apply_window_function(double *data, int size)
{
    for (int i = 0; i < size; i++)
    {
        // Hamming window
        data[i] *= 0.54 - 0.46 * cos(2 * M_PI * i / (size - 1));
    }
}

// Linear interpolation to estimate frequency amplitude
double interpolate_frequency(fftw_complex *out, double bin_width, double target_frequency, int size)
{
    int bin = (int)(target_frequency / bin_width);
    double real = out[bin][0];
    double imag = out[bin][1];
    double amplitude = sqrt(real * real + imag * imag);

    // Interpolate if possible
    if (bin > 0 && bin < size - 1)
    {
        double freq1 = bin * bin_width;
        double freq2 = (bin + 1) * bin_width;
        double amplitude1 = sqrt(out[bin][0] * out[bin][0] + out[bin][1] * out[bin][1]);
        double amplitude2 = sqrt(out[bin + 1][0] * out[bin + 1][0] + out[bin + 1][1] * out[bin + 1][1]);

        double t = (target_frequency - freq1) / (freq2 - freq1);
        amplitude = amplitude1 * (1 - t) + amplitude2 * t;
    }

    return amplitude;
}

int *get_frequencies_amplitude(float *data, int num_samples, double time, int target_frequencies[], int num_targets)
{
    if (num_samples < WINDOW_SIZE)
    {
        fprintf(stderr, "Data length is smaller than the window size\n");
        exit(1);
    }

    // Calculate window start
    int sample_index = (int)(time * SAMPLE_RATE);
    if (sample_index < 0 || sample_index + WINDOW_SIZE > num_samples)
    {
        fprintf(stderr, "Time point is out of range\n");
        exit(1);
    }

    // Prepare FFTW input and output with zero padding
    int padded_size = WINDOW_SIZE + PAD_SIZE;
    fftw_complex *in = (fftw_complex *)fftw_malloc(sizeof(fftw_complex) * padded_size);
    fftw_complex *out = (fftw_complex *)fftw_malloc(sizeof(fftw_complex) * padded_size);
    fftw_plan p = fftw_plan_dft_1d(padded_size, in, out, FFTW_FORWARD, FFTW_ESTIMATE);

    // Initialize input array with data and apply zero padding
    for (int i = 0; i < WINDOW_SIZE; i++)
    {
        in[i][0] = data[sample_index + i]; // Real part
        in[i][1] = 0.0;                    // Imaginary part
    }
    for (int i = WINDOW_SIZE; i < padded_size; i++)
    {
        in[i][0] = 0.0; // Zero padding
        in[i][1] = 0.0;
    }

    // Apply window function
    double *windowed_data = (double *)malloc(WINDOW_SIZE * sizeof(double));
    for (int i = 0; i < WINDOW_SIZE; i++)
    {
        windowed_data[i] = data[sample_index + i];
    }
    apply_window_function(windowed_data, WINDOW_SIZE);
    for (int i = 0; i < WINDOW_SIZE; i++)
    {
        in[i][0] = windowed_data[i]; // Real part
    }

    // Perform FFT
    fftw_execute(p);

    // Frequency bin resolution
    double bin_width = (double)SAMPLE_RATE / padded_size;

    int *tones = (int *)malloc(num_targets * sizeof(int));

    // Process each target frequency
    for (int i = 0; i < num_targets; i++)
    {
        double target_frequency = target_frequencies[i];
        double amplitude = interpolate_frequency(out, bin_width, target_frequency, padded_size);

        if (amplitude > SNR)
        {
            tones[i] = 1;
        }
        else
        {
            tones[i] = 0;
        }

        // Print result
        /*printf("Amplitude of frequency %f Hz at time %.2f seconds: %.2f\n",
               target_frequency, time, amplitude);*/
    }

    // Clean up
    fftw_destroy_plan(p);
    fftw_free(in);
    fftw_free(out);
    free(windowed_data);

    return tones;
}
