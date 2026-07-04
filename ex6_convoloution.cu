#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*__author__ = "Amin Amiri - tvp372"*/

// define CUDA kernel for convolution
__global__ void convolutionKernel(unsigned char* image, int width, int height, double* kernel) {

    int x = blockIdx.x * blockDim.x + threadIdx.x;
    int y = blockIdx.y * blockDim.y + threadIdx.y;

    if (x > 0 && x < width - 1 && y > 0 && y < height - 1) {
        int pixelOffset = (y * width + x) * 3;
        double resultRed = 0.0, resultGreen = 0.0, resultBlue = 0.0;

        for (int ky = -1; ky <= 1; ky++) {
            for (int kx = -1; kx <= 1; kx++) {
                int neighborOffset = ((y + ky) * width + (x + kx)) * 3;
                resultRed += image[neighborOffset] * kernel[(ky + 1) * 3 + (kx + 1)];
                resultGreen += image[neighborOffset + 1] * kernel[(ky + 1) * 3 + (kx + 1)];
                resultBlue += image[neighborOffset + 2] * kernel[(ky + 1) * 3 + (kx + 1)];
            }
        }

        image[pixelOffset] = (unsigned char)fmin(255.0, fmax(0.0, resultRed));
        
        image[pixelOffset + 1] = (unsigned char)fmin(255.0, fmax(0.0, resultGreen));
        image[pixelOffset + 2] = (unsigned char)fmin(255.0, fmax(0.0, resultBlue));
    }
}

  // function to apply convolution to an image using CUDA
void convolutionCUDA(unsigned char* image, int width, int height, double* kernel) {
    //allocate device memory for the image and kernel
    
    unsigned char* d_image;
    double* d_kernel;
    cudaMalloc((void**)&d_image, width * height * 3 * sizeof(unsigned char));
    cudaMalloc((void**)&d_kernel, 3 * 3 * sizeof(double));
    
    //copy data from host to device
    cudaMemcpy(d_image, image, width * height * 3 * sizeof(unsigned char), cudaMemcpyHostToDevice);
    cudaMemcpy(d_kernel, kernel, 3 * 3 * sizeof(double), cudaMemcpyHostToDevice);

    //define block and grid dimensions
    dim3 blockDim(16, 16);
    dim3 gridDim((width + blockDim.x - 1) / blockDim.x, (height + blockDim.y - 1) / blockDim.y);

    //launch the CUDA kernel
    convolutionKernel<<<gridDim, blockDim>>>(d_image, width, height, d_kernel);

    //copy the result back to the host
    cudaMemcpy(image, d_image, width * height * 3 * sizeof(unsigned char), cudaMemcpyDeviceToHost);

      // free device memory
    cudaFree(d_image);
    cudaFree(d_kernel);
}

int main() {
    //open the input image file for reading
    FILE* inputFile = fopen("input.ppm", "rb");
    if (!inputFile) {
        printf("Failed to open input.ppm\n");
        return 1;
    }

    int width, height, maxColor;
    char format[3];

    //read the PPM header to get image dimensions and maximum color value
    if (fscanf(inputFile, "%2s\n%d %d\n%d\n", format, &width, &height, &maxColor) != 4 || format[0] != 'P' || format[1] != '6') {
        printf("Invalid PPM file format\n");
        fclose(inputFile);
        return 1;
    }

    //allocate memory for the image data
    unsigned char* image = (unsigned char*)malloc(width * height * 3);

    //read the image data from the file
    if (fread(image, 1, width * height * 3, inputFile) != width * height * 3) {
        printf("Error reading image data\n");
        free(image);
        fclose(inputFile);
        return 1;
    }

    //close the input file
    fclose(inputFile);

    //define SHARPEN convolution kernel
    double kernel[3][3] = {
        { -1, -1, -1 },
        { -1, 10, -1 },
        { -1, -1, -1 }
    };

    //flatten the 2D kernel to a 1D array
    double* flatKernel = (double*)malloc(3 * 3 * sizeof(double));
    for (int i = 0; i < 3; i++) {
        for (int j = 0; j < 3; j++) {
            flatKernel[i * 3 + j] = kernel[i][j];
        }
    }

    //apply convolution using CUDA
    convolutionCUDA(image, width, height, flatKernel);

    //open the output image file for writing
    FILE* outputFile = fopen("output_convolution.ppm", "wb");
    //error handling
    if (!outputFile) {
        printf("Failed to create output_convolution.ppm\n");
        free(image);
        free(flatKernel);
        return 1;
    }

    //write the PPM header to the output file
    fprintf(outputFile, "P6\n%d %d\n%d\n", width, height, 255);

    //write the convolved image data to the output file
    fwrite(image, 1, width * height * 3, outputFile);

    //close the output file
    fclose(outputFile);

    //free the memory used by the image data and flatKernel array
    free(image);
    free(flatKernel);

    printf("Convolution applied and saved as output_convolution.ppm\n");
    printf("\nThe program finished successfully\n");

    return 0;
}
