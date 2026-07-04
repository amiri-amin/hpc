#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

// Function to apply convolution to an image
void convolution(unsigned char* image, int width, int height, double kernel[3][3]) {
    // Create temporary arrays for each color channel
    unsigned char* tempRed = (unsigned char*)malloc(width * height);
    unsigned char* tempGreen = (unsigned char*)malloc(width * height);
    unsigned char* tempBlue = (unsigned char*)malloc(width * height);

    // Iterate through each pixel in the image, excluding borders
    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            int pixelOffset = (y * width + x) * 3;
            double resultRed = 0.0, resultGreen = 0.0, resultBlue = 0.0;

            // Apply the convolution kernel
            for (int ky = -1; ky <= 1; ky++) {
                for (int kx = -1; kx <= 1; kx++) {
                    int neighborOffset = ((y + ky) * width + (x + kx)) * 3;
                    resultRed += image[neighborOffset] * kernel[ky + 1][kx + 1];
                    resultGreen += image[neighborOffset + 1] * kernel[ky + 1][kx + 1];
                    resultBlue += image[neighborOffset + 2] * kernel[ky + 1][kx + 1];
                }
            }

            // Update the temporary arrays for each color channel
            tempRed[y * width + x] = (unsigned char)fmin(255.0, fmax(0.0, resultRed));
            tempGreen[y * width + x] = (unsigned char)fmin(255.0, fmax(0.0, resultGreen));
            tempBlue[y * width + x] = (unsigned char)fmin(255.0, fmax(0.0, resultBlue));
        }
    }

    // Copy the result back to the original image
    for (int i = 0; i < width * height; i++) {
        image[i * 3] = tempRed[i];
        image[i * 3 + 1] = tempGreen[i];
        image[i * 3 + 2] = tempBlue[i];
    }

    // Free memory used by the temporary arrays
    free(tempRed);
    free(tempGreen);
    free(tempBlue);
}

int main() {
    // Open the input image file for reading
    FILE* inputFile = fopen("input.ppm", "rb");
    if (!inputFile) {
        printf("Failed to open input.ppm\n");
        return 1;
    }
    ///////////////////////////////////////////////////////////////////////////////
    clock_t start_time, end_time;
    double cpu_time_used;

    start_time = clock();  // Record the start time

    int width, height, maxColor;
    char format[3];

    // Read the PPM header to get image dimensions and maximum color value
    if (fscanf(inputFile, "%2s\n%d %d\n%d\n", format, &width, &height, &maxColor) != 4 || format[0] != 'P' || format[1] != '6') {
        printf("Invalid PPM file format\n");
        fclose(inputFile);
        return 1;
    }

    // Allocate memory for the image data
    unsigned char* image = (unsigned char*)malloc(width * height * 3);

    // Read the image data from the file
    if (fread(image, 1, width * height * 3, inputFile) != width * height * 3) {
        printf("Error reading image data\n");
        free(image);
        fclose(inputFile);
        return 1;
    }

    // Close the input file
    fclose(inputFile);

    // // define BLUR convolution kernel
    // double kernel[3][3] = {
    //     { 0.0625, 0.125 , 0.0625 },
    //     { 0.125,  0.25, 0.125 },
    //     { 0.0625, 0.125 , 0.0625 }
    // };
    // define SHARPEN convolution kernel
        double kernel[3][3] = {
        { -1, -1 , -1 },
        { -1,  10, -1 },
        { -1, -1 , -1 }
    };
    

    // Apply convolution
    convolution(image, width, height, kernel);

        /////////////////////////////////////////////////////////////////////////////
    end_time = clock();  // Record the end time
    cpu_time_used = ((double) (end_time - start_time)) / CLOCKS_PER_SEC;

    printf("Convolution applied and saved as output_convolution.ppm\n");
    printf("Execution Time: %f seconds\n", cpu_time_used);

    // Open the output image file for writing
    FILE* outputFile = fopen("output_convolution.ppm", "wb");
    if (!outputFile) {
        printf("Failed to create output_convolution.ppm\n");
        free(image);
        return 1;
    }

    // Write the PPM header to the output file
    fprintf(outputFile, "P6\n%d %d\n%d\n", width, height, 255);

    // Write the convolved image data to the output file
    fwrite(image, 1, width * height * 3, outputFile);

    // Close the output file
    fclose(outputFile);

    // Free the memory used by the image data
    free(image);

    printf("Convolution applied and saved as output_convolution.ppm\n");

    return 0;
}
