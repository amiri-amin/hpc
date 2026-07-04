#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to apply a Gaussian blur to an image
void gaussianBlur(unsigned char* image, int width, int height, double sigma, int numIterations) {
    // Calculate the kernel size based on the sigma
    int kernelSize = (int)(6 * sigma) + 1;

    // Ensure that the kernel size is odd
    if (kernelSize % 2 == 0) {
        kernelSize++;
    }

    // Calculate the center of the kernel
    int kernelCenter = kernelSize / 2;

    // Allocate memory for the kernel
    double* kernel = (double*)malloc(kernelSize * sizeof(double));

    // Generate the 1D Gaussian kernel
    double total = 0.0;
    for (int i = 0; i < kernelSize; i++) {
        int x = i - kernelCenter;
        kernel[i] = exp(-((x * x) / (2 * sigma * sigma)));
        total += kernel[i];
    }

    // Normalize the kernel
    for (int i = 0; i < kernelSize; i++) {
        kernel[i] /= total;
    }

    // Create a temporary image to store the blurred result
    unsigned char* tempImage = (unsigned char*)malloc(width * height * 3);

    // Apply the Gaussian blur for the specified number of iterations
    for (int iteration = 0; iteration < numIterations; iteration++) {
        // Apply the blur horizontally
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                double red = 0.0, green = 0.0, blue = 0.0;

                for (int i = 0; i < kernelSize; i++) {
                    int nx = x - kernelCenter + i;
                    if (nx >= 0 && nx < width) {
                        int pixelOffset = (y * width + nx) * 3;
                        red += kernel[i] * image[pixelOffset];
                        green += kernel[i] * image[pixelOffset + 1];
                        blue += kernel[i] * image[pixelOffset + 2];
                    }
                }

                int pixelOffset = (y * width + x) * 3;
                tempImage[pixelOffset] = (unsigned char)red;
                tempImage[pixelOffset + 1] = (unsigned char)green;
                tempImage[pixelOffset + 2] = (unsigned char)blue;
            }
        }

        // Apply the blur vertically
        for (int y = 0; y < height; y++) {
            for (int x = 0; x < width; x++) {
                double red = 0.0, green = 0.0, blue = 0.0;

                for (int i = 0; i < kernelSize; i++) {
                    int ny = y - kernelCenter + i;
                    if (ny >= 0 && ny < height) {
                        int pixelOffset = (ny * width + x) * 3;
                        red += kernel[i] * tempImage[pixelOffset];
                        green += kernel[i] * tempImage[pixelOffset + 1];
                        blue += kernel[i] * tempImage[pixelOffset + 2];
                    }
                }

                int pixelOffset = (y * width + x) * 3;
                image[pixelOffset] = (unsigned char)red;
                image[pixelOffset + 1] = (unsigned char)green;
                image[pixelOffset + 2] = (unsigned char)blue;
            }
        }
    }

    // Free memory used by the kernel and temporary image
    free(kernel);
    free(tempImage);
}

int main() {
    // Open the input image file for reading
    FILE* inputFile = fopen("input.ppm", "rb");
    if (!inputFile) {
        printf("Failed to open input.ppm\n");
        return 1;
    }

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

    // Apply a Gaussian blur with a given sigma and number of iterations
    double sigma = 2.0; // You can adjust the sigma value
    int numIterations = 5; // You can adjust the number of iterations

    gaussianBlur(image, width, height, sigma, numIterations);

    // Open the output image file for writing
    FILE* outputFile = fopen("output_gaussian_blurredimage.ppm", "wb");
    if (!outputFile) {
        printf("Failed to create output_gaussian_blurredimage.ppm\n");
        free(image);
        return 1;
    }

    // Write the PPM header to the output file
    fprintf(outputFile, "P6\n%d %d\n%d\n", width, height, maxColor);

    // Write the blurred image data to the output file
    fwrite(image, 1, width * height * 3, outputFile);

    // Close the output file
    fclose(outputFile);

    // Free the memory used by the image data
    free(image);

    printf("Image Gaussian blurred and saved as output_gaussian_blurredimage.ppm\n");

    return 0;
}
