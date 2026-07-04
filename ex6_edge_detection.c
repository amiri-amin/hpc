#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function to apply edge detection to an image
void edgeDetection(unsigned char* image, int width, int height, double threshold) {
    // Create a temporary image to store the result
    unsigned char* tempImage = (unsigned char*)malloc(width * height * 3);

    // Define fixed colors for edges and non-edges
    unsigned char edgeColor[3] = {255, 255, 255};  // White
    unsigned char nonEdgeColor[3] = {0, 0, 0};     // Black

    // Calculate the gradient magnitude and apply the threshold
    for (int y = 1; y < height - 1; y++) {
        for (int x = 1; x < width - 1; x++) {
            int pixelOffset = (y * width + x) * 3;
            double gradientX = 0.0, gradientY = 0.0;

            // Calculate the gradient in the X direction using central difference
            gradientX = image[pixelOffset + 3] - image[pixelOffset - 3];

            // Calculate the gradient in the Y direction using central difference
            gradientY = image[pixelOffset + width * 3] - image[pixelOffset - width * 3];

            // Calculate the gradient magnitude
            double magnitude = sqrt(gradientX * gradientX + gradientY * gradientY);

            // Apply the threshold and set the pixel color
            if (magnitude > threshold) {
                tempImage[pixelOffset] = edgeColor[0];
                tempImage[pixelOffset + 1] = edgeColor[1];
                tempImage[pixelOffset + 2] = edgeColor[2];
            } else {
                tempImage[pixelOffset] = nonEdgeColor[0];
                tempImage[pixelOffset + 1] = nonEdgeColor[1];
                tempImage[pixelOffset + 2] = nonEdgeColor[2];
            }
        }
    }

    // Copy the result back to the original image
    for (int i = 0; i < width * height * 3; i++) {
        image[i] = tempImage[i];
    }

    // Free memory used by the temporary image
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

    // Apply edge detection with a configurable threshold
    double threshold = 0.1; // You can adjust the threshold value
    edgeDetection(image, width, height, threshold);

    // Open the output image file for writing
    FILE* outputFile = fopen("output_edge_detection.ppm", "wb");
    if (!outputFile) {
        printf("Failed to create output_edge_detection.ppm\n");
        free(image);
        return 1;
    }

    // Write the PPM header to the output file
    fprintf(outputFile, "P6\n%d %d\n%d\n", width, height, maxColor);

    // Write the edge-detected image data to the output file
    fwrite(image, 1, width * height * 3, outputFile);

    // Close the output file
    fclose(outputFile);

    // Free the memory used by the image data
    free(image);

    printf("Edge detection applied and saved as output_edge_detection.ppm\n");

    return 0;
}
