#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define PI 3.14159265358979323846

// Structure for storing a 3D volume
typedef struct
{
    float *data;
    float **rows;
    float ***sheet;
} Volume;


// Function to allocate memory for 3D volume
int createVolume(Volume *v, int n)
{
    v->data = NULL;
    v->rows = NULL;
    v->sheet = NULL;

  v->data = (float *)malloc((size_t)n * n * n * sizeof(float));

v->rows = (float **)malloc((size_t)n * n * sizeof(float *));

v->sheet = (float ***)malloc((size_t)n * sizeof(float **));

    if (v->data == NULL || v->rows == NULL ||
        v->sheet == NULL)
    {
        free(v->data);
        free(v->rows);
        free(v->sheet);

        v->data = NULL;
        v->rows = NULL;
        v->sheet = NULL;

        return 0;
    }

    // Connect pointers with the main memory block
    for (int z = 0; z < n; z++)
    {
        v->sheet[z] = v->rows + z * n;

        for (int y = 0; y < n; y++)
        {
            v->sheet[z][y] =
                v->data + z * n * n + y * n;
        }
    }

    return 1;
}


// Function to free allocated memory
void freeVolume(Volume *v)
{
    free(v->data);
    free(v->rows);
    free(v->sheet);

    v->data = NULL;
    v->rows = NULL;
    v->sheet = NULL;
}


// Check whether N is a power of 2
int isPowerOfTwo(int n)
{
    return n > 0 && (n & (n - 1)) == 0;
}


// Function to swap two values
void swap(float *a, float *b)
{
    float temp = *a;
    *a = *b;
    *b = temp;
}


// Function to perform 1D FFT
void fft1D(float *real, float *imag, int n)
{
    int j = 0;

    // Arrange values in bit-reversed order
    for (int i = 1; i < n; i++)
    {
        int bit = n / 2;

        while (bit > 0 && (j & bit))
        {
            j = j ^ bit;
            bit = bit / 2;
        }

        j = j ^ bit;

        if (i < j)
        {
            swap(&real[i], &real[j]);
            swap(&imag[i], &imag[j]);
        }
    }

    // Perform FFT calculations
    for (int size = 2; size <= n; size *= 2)
    {
        double angle = -2.0 * PI / size;

        float wr = (float)cos(angle);
        float wi = (float)sin(angle);

        for (int start = 0; start < n; start += size)
        {
            float currentR = 1.0;
            float currentI = 0.0;

            for (int k = 0; k < size / 2; k++)
            {
                int even = start + k;
                int odd = even + size / 2;

                float tr = currentR * real[odd]
                         - currentI * imag[odd];

                float ti = currentR * imag[odd]
                         + currentI * real[odd];

                real[odd] = real[even] - tr;
                imag[odd] = imag[even] - ti;

                real[even] = real[even] + tr;
                imag[even] = imag[even] + ti;

                float nextR = currentR * wr - currentI * wi;
                float nextI = currentR * wi + currentI * wr;

                currentR = nextR;
                currentI = nextI;
            }
        }
    }
}


// Function to perform 2D FFT
int fft2D(float **realSheet, float **imagSheet, int n)
{
 float *tempReal = (float *)malloc((size_t)n * sizeof(float));

float *tempImag = (float *)malloc((size_t)n * sizeof(float));

    if (tempReal == NULL || tempImag == NULL)
    {
        free(tempReal);
        free(tempImag);
        return 0;
    }

    // First perform FFT on rows
    for (int i = 0; i < n; i++)
    {
        fft1D(realSheet[i], imagSheet[i], n);
    }

    // Then perform FFT on columns
    for (int col = 0; col < n; col++)
    {
        // Copy column into temporary arrays
        for (int row = 0; row < n; row++)
        {
            tempReal[row] = realSheet[row][col];
            tempImag[row] = imagSheet[row][col];
        }

        // Apply FFT on the column
        fft1D(tempReal, tempImag, n);

        // Copy results back
        for (int row = 0; row < n; row++)
        {
            realSheet[row][col] = tempReal[row];
            imagSheet[row][col] = tempImag[row];
        }
    }

    free(tempReal);
    free(tempImag);

    return 1;
}


// Main function
int main()
{
    FILE *fp;
    int n;

    // Open input file
    fp = fopen("grid3d.txt", "r");

    if (fp == NULL)
    {
        printf("Error opening grid3d.txt\n");
        return 1;
    }

    // Read dimension
    if (fscanf(fp, "%d", &n) != 1 || !isPowerOfTwo(n))
    {
        printf("Invalid dimension! N must be a power of 2.\n");
        fclose(fp);
        return 1;
    }

    // Create original real and imaginary volumes
    Volume real = {NULL, NULL, NULL};
    Volume imag = {NULL, NULL, NULL};

    if (!createVolume(&real, n) ||
        !createVolume(&imag, n))
    {
        printf("Memory allocation failed.\n");

        freeVolume(&real);
        freeVolume(&imag);
        fclose(fp);

        return 1;
    }

    // Read input values from file
    for (int z = 0; z < n; z++)
    {
        for (int y = 0; y < n; y++)
        {
            for (int x = 0; x < n; x++)
            {
                if (fscanf(fp, "%f",
                    &real.sheet[z][y][x]) != 1)
                {
                    printf("Invalid or incomplete input file.\n");

                    freeVolume(&real);
                    freeVolume(&imag);
                    fclose(fp);

                    return 1;
                }

                // Initially imaginary values are zero
                imag.sheet[z][y][x] = 0.0;
            }
        }
    }

    fclose(fp);


    // STAGE 1: Apply 2D FFT on every original sheet
    printf("Stage 1: Applying 2D FFT...\n");

    for (int z = 0; z < n; z++)
    {
        if (!fft2D(real.sheet[z], imag.sheet[z], n))
        {
            printf("Memory allocation failed during FFT.\n");

            freeVolume(&real);
            freeVolume(&imag);

            return 1;
        }
    }


    // STAGE 2: Allocate transposed volumes
    Volume transReal = {NULL, NULL, NULL};
    Volume transImag = {NULL, NULL, NULL};

    if (!createVolume(&transReal, n) ||
        !createVolume(&transImag, n))
    {
        printf("Memory allocation failed.\n");

        freeVolume(&real);
        freeVolume(&imag);
        freeVolume(&transReal);
        freeVolume(&transImag);

        return 1;
    }

    printf("Stage 2: Transposing 3D volume...\n");

    // Transpose the 3D volume
    for (int z = 0; z < n; z++)
    {
        for (int y = 0; y < n; y++)
        {
            for (int x = 0; x < n; x++)
            {
                transReal.sheet[z][y][x] =
                    real.sheet[x][y][z];

                transImag.sheet[z][y][x] =
                    imag.sheet[x][y][z];
            }
        }
    }


    // STAGE 3: Apply 2D FFT on transposed sheets
    printf("Stage 3: Applying final 2D FFT...\n");

    for (int z = 0; z < n; z++)
    {
        if (!fft2D(transReal.sheet[z],
                   transImag.sheet[z], n))
        {
            printf("Memory allocation failed during FFT.\n");

            freeVolume(&real);
            freeVolume(&imag);
            freeVolume(&transReal);
            freeVolume(&transImag);

            return 1;
        }
    }


    // Display final magnitude of slice z = 0
    printf("\nFinal FFT Spectrum (z = 0):\n\n");

    for (int y = 0; y < n; y++)
    {
        for (int x = 0; x < n; x++)
        {
            float r = transReal.sheet[0][y][x];
            float im = transImag.sheet[0][y][x];

            float magnitude = sqrt(r * r + im * im);

            printf("%8.2f ", magnitude);
        }

        printf("\n");
    }


    // Free all allocated memory
    freeVolume(&real);
    freeVolume(&imag);

    freeVolume(&transReal);
    freeVolume(&transImag);

    printf("\nAll memory freed successfully.\n");

    return 0;
}
