#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to generate an image with a configurable sine wave
void generateSineWaveImage(unsigned char* image, int width, int height, double amplitude, double period) {
    // Calculate the wavelength based on the period
    double wavelength = (double)width / period;

    // Define the background color (black)
    unsigned char backgroundColor[3] = {0, 0, 0};

    // Calculate the center of the image in the Y direction
    int centerY = height / 2;

    // Generate the sine wave
    for (int x = 0; x < width; x++) {
        // Calculate the corresponding Y position on the sine wave
        double sineValue = amplitude * sin(2 * M_PI * x / wavelength);

        // Calculate the actual Y position by offsetting from the center
        int y = centerY + (int)sineValue;

        // Check if the Y position is within the image boundaries
        if (y >= 0 && y < height) {
            int pixelOffset = (y * width + x) * 3;

            // Set the pixel color (white) for the sine wave
            image[pixelOffset] = 255;
            image[pixelOffset + 1] = 255;
            image[pixelOffset + 2] = 255;
        }
    }
}

int main() {
    int width = 800;  // You can adjust the width of the image
    int height = 400; // You can adjust the height of the image

    // Allocate memory for the image data
    unsigned char* image = (unsigned char*)malloc(width * height * 3);

    // Generate the sine wave with configurable amplitude and period
    double amplitude = 100.0;  // You can adjust the amplitude of the sine wave
    double period = 2.0;    // You can adjust the period of the sine wave
    generateSineWaveImage(image, width, height, amplitude, period);

    // Open the output image file for writing
    FILE* outputFile = fopen("output_sine_wave.ppm", "wb");
    if (!outputFile) {
        printf("Failed to create output_sine_wave.ppm\n");
        free(image);
        return 1;
    }

    // Write the PPM header to the output file
    fprintf(outputFile, "P6\n%d %d\n255\n", width, height);

    // Write the sine wave image data to the output file
    fwrite(image, 1, width * height * 3, outputFile);

    // Close the output file
    fclose(outputFile);

    // Free the memory used by the image data
    free(image);

    printf("Sine wave image generated and saved as output_sine_wave.ppm\n");

    return 0;
}
