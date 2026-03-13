#include <stdio.h>  // Use standard input and output
#include <stdlib.h> // Use standard library functions
#include <string.h> // Use text string functions
#include <math.h>   // Use math functions

//Ege Germen
//220201039



// Define PI number if it is missing
#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// List of helper functions for Canny filter
void applyGaussianFilter();
void nonMaxSuppression(int **magnitude, double **direction, int **output);

void hysteresisThresholding(int **nmsPixels, int lowThresh, int highThresh);




// Box to hold image info (width, height, pixels)
typedef struct {
    int width;
    int height;
    int maxGray;
    int **pixels;
    int isLoaded;
} Image;

// Variable for the active image
Image currentImage = {0, 0, 0, NULL, 0};

// List of all functions used in this program
void displayMenu();
void loadImage();
void zoomShrinkImage();
void applyFilters();
void edgeDetection();
void computeLBP();
void saveImage();

void freeImage(Image *img);
int** allocateMatrix(int rows, int cols);
void freeMatrix(int **matrix, int rows);
void applyAverageFilter();
void applyMedianFilter();
void applySobelFilter();
void applyPrewittFilter();

void applyCannyFilter();
int compare(const void *a, const void *b);

// Main program starts here
int main() {
    int choice;

    printf("\n- Image Processing Application -\n");
    printf("Supports PGM (P2) and (P5) format images");

    // Loop forever until user chooses exit
    while (1) {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Check user selection
        switch (choice) {
            case 1:
                loadImage(); // Open an image
                break;
            case 2:
                zoomShrinkImage(); // Change image size
                break;
            case 3:
                applyFilters(); // Use smooth filters
                break;
            case 4:
                edgeDetection(); // Find edges
                break;
            case 5:
                computeLBP(); // Calculate texture
                break;
            case 6:
                saveImage(); // Save to file
                break;
            case 0:
                printf("Exiting program...\n");
                freeImage(&currentImage); // Clean memory
                return 0; // Stop program
            default:
                printf("Invalid choice! Please try again.\n");
        }
        printf("\n");
    }

    return 0;
}

// Show the menu options
void displayMenu() {
    printf("\n========== MENU ==========\n");
    printf("1 - Load Image\n");
    printf("2 - Zoom/Shrink Image\n");
    printf("3 - Apply Filter\n");
    printf("4 - Edge Detection\n");
    printf("5 - Compute LBP\n");
    printf("6 - Save Image\n");
    printf("0 - Exit\n");
    printf("==========================\n");
}

// Create memory space for the image pixels
int** allocateMatrix(int rows, int cols) {
    int **matrix = (int **)malloc(rows * sizeof(int *));
    if (matrix == NULL) {
        printf("Memory allocation failed!\n");
        return NULL;
    }

    for (int i = 0; i < rows; i++) {
        matrix[i] = (int *)malloc(cols * sizeof(int));
        if (matrix[i] == NULL) {
            printf("Memory allocation failed!\n");
            for (int j = 0; j < i; j++) {
                free(matrix[j]);
            }
            free(matrix);
            return NULL;
        }
    }
    return matrix;
}

// Clear memory used by the matrix
void freeMatrix(int **matrix, int rows) {
    if (matrix != NULL) {
        for (int i = 0; i < rows; i++) {
            if (matrix[i] != NULL) {
                free(matrix[i]);
            }
        }
        free(matrix);
    }
}

// Reset the image structure
void freeImage(Image *img) {
    if (img->pixels != NULL) {
        freeMatrix(img->pixels, img->height);
        img->pixels = NULL;
    }
    img->isLoaded = 0;
}

void loadImage() {
    char filename[256];
    FILE *file;
    char magic[3];

    printf("Enter the PGM image file path: ");
    scanf("%s", filename);

    file = fopen(filename, "rb");  // Open file in binary mode
    if (file == NULL) {
        printf("Error: Cannot open file '%s'\n", filename);
        return;
    }

    // Read the file type ID
    fscanf(file, "%s", magic);
    if (strcmp(magic, "P2") != 0 && strcmp(magic, "P5") != 0) {
        printf("Error: Only P2 (ASCII) and P5 (Binary) PGM formats are supported.\n");
        fclose(file);
        return;
    }

    // Ignore comment lines
    char ch = getc(file);
    while (ch == '#' || ch == '\n' || ch == ' ' || ch == '\t' || ch == '\r') {
        if (ch == '#') {
            while (getc(file) != '\n');
        }
        ch = getc(file);
    }
    ungetc(ch, file);

    // Clear old image if it exists
    if (currentImage.isLoaded) {
        freeImage(&currentImage);
    }

    // Get width, height and max color value
    fscanf(file, "%d %d", &currentImage.width, &currentImage.height);
    fscanf(file, "%d", &currentImage.maxGray);

    // Move past the new line
    fgetc(file);

    // Make space in memory for pixels
    currentImage.pixels = allocateMatrix(currentImage.height, currentImage.width);
    if (currentImage.pixels == NULL) {
        fclose(file);
        return;
    }

    // Read pixels depending on file type
    if (strcmp(magic, "P5") == 0) {
        // This is binary format
        printf("Loading P5 (binary) format...\n");
        for (int i = 0; i < currentImage.height; i++) {
            for (int j = 0; j < currentImage.width; j++) {
                unsigned char pixel;
                fread(&pixel, sizeof(unsigned char), 1, file);
                currentImage.pixels[i][j] = (int)pixel;
            }
        }
    } else {
        // This is text format (P2)
        printf("Loading P2 (ASCII) format...\n");
        for (int i = 0; i < currentImage.height; i++) {
            for (int j = 0; j < currentImage.width; j++) {
                fscanf(file, "%d", &currentImage.pixels[i][j]);
            }
        }
    }

    fclose(file);
    currentImage.isLoaded = 1;

    printf("Image loaded successfully!\n");
    printf("Format: %s\n", magic);
    printf("Dimensions: %dx%d, Max Gray: %d\n",
           currentImage.width, currentImage.height, currentImage.maxGray);
}

void zoomShrinkImage() {
    if (!currentImage.isLoaded) {
        printf("Error: No image loaded. Please load an image first.\n");
        return;
    }

    int choice;
    printf("\n1 - Zoom 2x\n");
    printf("2 - Zoom 3x\n");
    printf("3 - Shrink 0.5x\n");
    printf("4 - Shrink 0.25x\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    int newWidth, newHeight;
    int **newPixels;

    if (choice == 1 || choice == 2) {
        // Make image bigger
        int factor = (choice == 1) ? 2 : 3;
        newWidth = currentImage.width * factor;
        newHeight = currentImage.height * factor;

        newPixels = allocateMatrix(newHeight, newWidth);
        if (newPixels == NULL) return;

        // Copy value from old pixel
        for (int i = 0; i < newHeight; i++) {
            for (int j = 0; j < newWidth; j++) {
                int origI = i / factor;
                int origJ = j / factor;
                newPixels[i][j] = currentImage.pixels[origI][origJ];
            }
        }

        printf("Image zoomed %dx successfully!\n", factor);
    }
    else if (choice == 3 || choice == 4) {
        // Make image smaller
        int factor = (choice == 3) ? 2 : 4;
        newWidth = currentImage.width / factor;
        newHeight = currentImage.height / factor;

        if (newWidth == 0 || newHeight == 0) {
            printf("Error: Image too small to shrink by this factor.\n");
            return;
        }

        newPixels = allocateMatrix(newHeight, newWidth);
        if (newPixels == NULL) return;

        // Calculate average of pixel block
        for (int i = 0; i < newHeight; i++) {
            for (int j = 0; j < newWidth; j++) {
                int sum = 0;
                for (int di = 0; di < factor; di++) {
                    for (int dj = 0; dj < factor; dj++) {
                        sum += currentImage.pixels[i * factor + di][j * factor + dj];
                    }
                }
                newPixels[i][j] = sum / (factor * factor);
            }
        }

        printf("Image shrunk %.2fx successfully!\n", 1.0 / factor);
    }
    else {
        printf("Invalid choice!\n");
        return;
    }

    // Update the global image
    freeMatrix(currentImage.pixels, currentImage.height);
    currentImage.pixels = newPixels;
    currentImage.width = newWidth;
    currentImage.height = newHeight;
}

void applyFilters() {
    if (!currentImage.isLoaded) {
        printf("Error: No image loaded. Please load an image first.\n");
        return;
    }

    int choice;
    printf("\n1 - Average Filter (3x3)\n");
    printf("2 - Median Filter (3x3)\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            applyAverageFilter();
            break;
        case 2:
            applyMedianFilter();
            break;
        default:
            printf("Invalid choice!\n");
    }
}

void applyAverageFilter() {
    int **newPixels = allocateMatrix(currentImage.height, currentImage.width);
    if (newPixels == NULL) return;

    // Use Average filter
    for (int i = 0; i < currentImage.height; i++) {
        for (int j = 0; j < currentImage.width; j++) {
            int sum = 0;
            int count = 0;

            // Check pixels around the center
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    int ni = i + di;
                    int nj = j + dj;

                    // Check if pixel is inside image
                    if (ni >= 0 && ni < currentImage.height &&
                        nj >= 0 && nj < currentImage.width) {
                        sum += currentImage.pixels[ni][nj];
                        count++;
                    }
                }
            }

            newPixels[i][j] = sum / count;
        }
    }

    // Update the global image
    freeMatrix(currentImage.pixels, currentImage.height);
    currentImage.pixels = newPixels;

    printf("Average filter applied successfully!\n");
}

int compare(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void applyMedianFilter() {
    int **newPixels = allocateMatrix(currentImage.height, currentImage.width);
    if (newPixels == NULL) return;

    // Use Median filter
    for (int i = 0; i < currentImage.height; i++) {
        for (int j = 0; j < currentImage.width; j++) {
            int values[9];
            int count = 0;

            // Check pixels around the center
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    int ni = i + di;
                    int nj = j + dj;

                    // Check if pixel is inside image
                    if (ni >= 0 && ni < currentImage.height &&
                        nj >= 0 && nj < currentImage.width) {
                        values[count++] = currentImage.pixels[ni][nj];
                    }
                }
            }

            // Sort numbers and find the middle one
            qsort(values, count, sizeof(int), compare);
            newPixels[i][j] = values[count / 2];
        }
    }

    // Update the global image
    freeMatrix(currentImage.pixels, currentImage.height);
    currentImage.pixels = newPixels;

    printf("Median filter applied successfully!\n");
}

void edgeDetection() {
    if (!currentImage.isLoaded) {
        printf("Error: No image loaded. Please load an image first.\n");
        return;
    }

    int choice;
    printf("\n1 - Sobel Edge Filter\n");
    printf("2 - Prewitt Edge Filter\n");
    printf("3 - Canny Edge Filter\n");
    printf("Enter choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            applySobelFilter();
            break;
        case 2:
            applyPrewittFilter();
            break;
        case 3:
            applyCannyFilter();
            break;
        default:
            printf("Invalid choice!\n");
    }
}

void applySobelFilter() {
    int **newPixels = allocateMatrix(currentImage.height, currentImage.width);
    if (newPixels == NULL) return;

    // Sobel matrices
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    for (int i = 1; i < currentImage.height - 1; i++) {
        for (int j = 1; j < currentImage.width - 1; j++) {
            int sumX = 0, sumY = 0;

            // Calculate values
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    int pixel = currentImage.pixels[i + di][j + dj];
                    sumX += pixel * Gx[di + 1][dj + 1];
                    sumY += pixel * Gy[di + 1][dj + 1];
                }
            }

            // Calculate strength of edge
            int magnitude = (int)sqrt(sumX * sumX + sumY * sumY);
            if (magnitude > 255) magnitude = 255;
            newPixels[i][j] = magnitude;
        }
    }

    // Set edges of image to black
    for (int i = 0; i < currentImage.height; i++) {
        newPixels[i][0] = 0;
        newPixels[i][currentImage.width - 1] = 0;
    }
    for (int j = 0; j < currentImage.width; j++) {
        newPixels[0][j] = 0;
        newPixels[currentImage.height - 1][j] = 0;
    }

    // Update the global image
    freeMatrix(currentImage.pixels, currentImage.height);
    currentImage.pixels = newPixels;

    printf("Sobel edge filter applied successfully!\n");
}

void applyPrewittFilter() {
    int **newPixels = allocateMatrix(currentImage.height, currentImage.width);
    if (newPixels == NULL) return;

    // Prewitt matrices
    int Gx[3][3] = {{-1, 0, 1}, {-1, 0, 1}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -1, -1}, {0, 0, 0}, {1, 1, 1}};

    for (int i = 1; i < currentImage.height - 1; i++) {
        for (int j = 1; j < currentImage.width - 1; j++) {
            int sumX = 0, sumY = 0;

            // Calculate values
            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    int pixel = currentImage.pixels[i + di][j + dj];
                    sumX += pixel * Gx[di + 1][dj + 1];
                    sumY += pixel * Gy[di + 1][dj + 1];
                }
            }

            // Calculate strength of edge
            int magnitude = (int)sqrt(sumX * sumX + sumY * sumY);
            if (magnitude > 255) magnitude = 255;
            newPixels[i][j] = magnitude;
        }
    }

    // Set edges of image to black
    for (int i = 0; i < currentImage.height; i++) {
        newPixels[i][0] = 0;
        newPixels[i][currentImage.width - 1] = 0;
    }
    for (int j = 0; j < currentImage.width; j++) {
        newPixels[0][j] = 0;
        newPixels[currentImage.height - 1][j] = 0;
    }

    // Update the global image
    freeMatrix(currentImage.pixels, currentImage.height);
    currentImage.pixels = newPixels;

    printf("Prewitt edge filter applied successfully!\n");
}

void applyCannyFilter() {
    if (!currentImage.isLoaded) {
        printf("Error: No image loaded!\n");
        return;
    }

    printf("Running Canny Edge Detection...\n");

    // Step 1: Blur image to remove noise
    // This changes the main image
    applyGaussianFilter();
    printf("[1/4] Gaussian Blur applied.\n");

    int rows = currentImage.height;
    int cols = currentImage.width;

    // Make temporary memory space
    int **magnitude = allocateMatrix(rows, cols);
    int **nmsImage = allocateMatrix(rows, cols);

    // Make space for direction values (decimal numbers)
    double **direction = (double **)malloc(rows * sizeof(double *));
    if (direction) {
        for(int i=0; i<rows; i++) direction[i] = (double *)malloc(cols * sizeof(double));
    }

    if (!magnitude || !direction || !nmsImage) {
        printf("Memory allocation failed!\n");
        // Normally we should cleanup and exit, but returning for simplicity.
        return;
    }

    // Step 2: Find edges and their direction
    int Gx[3][3] = {{-1, 0, 1}, {-2, 0, 2}, {-1, 0, 1}};
    int Gy[3][3] = {{-1, -2, -1}, {0, 0, 0}, {1, 2, 1}};

    for (int i = 1; i < rows - 1; i++) {
        for (int j = 1; j < cols - 1; j++) {
            int sumX = 0, sumY = 0;

            for (int di = -1; di <= 1; di++) {
                for (int dj = -1; dj <= 1; dj++) {
                    int val = currentImage.pixels[i + di][j + dj];
                    sumX += val * Gx[di + 1][dj + 1];
                    sumY += val * Gy[di + 1][dj + 1];
                }
            }

            // Calculate edge strength
            magnitude[i][j] = (int)sqrt(sumX * sumX + sumY * sumY);

            // Calculate angle in degrees
            direction[i][j] = atan2(sumY, sumX) * 180.0 / M_PI;
        }
    }
    printf("[2/4] Gradient and Direction calculated.\n");

    // Step 3: Make edges thin
    nonMaxSuppression(magnitude, direction, nmsImage);
    printf("[3/4] Non-Maximum Suppression applied.\n");

    // Step 4: Connect weak edges to strong edges
    // Save result to the main image
    // Use values 40 and 100 for limits
    hysteresisThresholding(nmsImage, 40, 100);
    printf("[4/4] Hysteresis Thresholding applied.\n");

    // Free the memory
    freeMatrix(magnitude, rows);
    freeMatrix(nmsImage, rows);
    for(int i=0; i<rows; i++) free(direction[i]);
    free(direction);

    printf("Canny Edge Filter applied successfully.\n");
}

void computeLBP() {
    if (!currentImage.isLoaded) {
        printf("Error: No image loaded. Please load an image first.\n");
        return;
    }

    int **newPixels = allocateMatrix(currentImage.height, currentImage.width);
    if (newPixels == NULL) return;

    // Calculate LBP for every pixel
    for (int i = 1; i < currentImage.height - 1; i++) {
        for (int j = 1; j < currentImage.width - 1; j++) {
            int center = currentImage.pixels[i][j];
            int lbpCode = 0;

            // Get 8 neighbors around the pixel
            int neighbors[8] = {
                currentImage.pixels[i-1][j-1], // Top-left
                currentImage.pixels[i-1][j],   // Top
                currentImage.pixels[i-1][j+1], // Top-right
                currentImage.pixels[i][j+1],   // Right
                currentImage.pixels[i+1][j+1], // Bottom-right
                currentImage.pixels[i+1][j],   // Bottom
                currentImage.pixels[i+1][j-1], // Bottom-left
                currentImage.pixels[i][j-1]    // Left
            };

            // Create the code from neighbors
            for (int k = 0; k < 8; k++) {
                if (neighbors[k] >= center) {
                    lbpCode |= (1 << k);
                }
            }

            newPixels[i][j] = lbpCode;
        }
    }

    // Set edges of image to 0
    for (int i = 0; i < currentImage.height; i++) {
        newPixels[i][0] = 0;
        newPixels[i][currentImage.width - 1] = 0;
    }
    for (int j = 0; j < currentImage.width; j++) {
        newPixels[0][j] = 0;
        newPixels[currentImage.height - 1][j] = 0;
    }

    // Update the global image
    freeMatrix(currentImage.pixels, currentImage.height);
    currentImage.pixels = newPixels;
    currentImage.maxGray = 255;

    printf("LBP computed successfully!\n");
}

void saveImage() {
    if (!currentImage.isLoaded) {
        printf("Error: No image loaded. Nothing to save.\n");
        return;
    }

    char filename[256];
    FILE *file;
    int format;

    printf("Select format:\n");
    printf("1 - P2 (ASCII - readable but large)\n");
    printf("2 - P5 (Binary - smaller, faster)\n");
    printf("Enter choice: ");
    scanf("%d", &format);

    printf("Enter output filename (e.g., output.pgm): ");
    scanf("%s", filename);

    file = fopen(filename, "wb");
    if (file == NULL) {
        printf("Error: Cannot create file '%s'\n", filename);
        return;
    }

    if (format == 2) {
        // P5 is binary format (good for big files)
        fprintf(file, "P5\n");
        fprintf(file, "%d %d\n", currentImage.width, currentImage.height);
        fprintf(file, "%d\n", currentImage.maxGray);

        // Save pixels as bytes
        for (int i = 0; i < currentImage.height; i++) {
            for (int j = 0; j < currentImage.width; j++) {
                unsigned char pixel = (unsigned char)currentImage.pixels[i][j];
                fwrite(&pixel, sizeof(unsigned char), 1, file);
            }
        }

        printf("Image saved in P5 (binary) format!\n");
    } else {
        // P2 is text format
        fprintf(file, "P2\n");
        fprintf(file, "%d %d\n", currentImage.width, currentImage.height);
        fprintf(file, "%d\n", currentImage.maxGray);

        // Save pixels as text numbers
        int charCount = 0;
        for (int i = 0; i < currentImage.height; i++) {
            for (int j = 0; j < currentImage.width; j++) {
                char buffer[16];
                sprintf(buffer, "%d ", currentImage.pixels[i][j]);
                int len = strlen(buffer);

                if (charCount + len > 70) {
                    fprintf(file, "\n");
                    charCount = 0;
                }

                fprintf(file, "%s", buffer);
                charCount += len;
            }
        }
        fprintf(file, "\n");

        printf("Image saved in P2 (ASCII) format!\n");
    }

    fclose(file);
    printf("File: '%s'\n", filename);
    printf("Dimensions: %dx%d\n", currentImage.width, currentImage.height);
}


// CANNY HELPER FUNCTIONS
// 1. Gaussian Filter (5x5)
void applyGaussianFilter() {
    int **newPixels = allocateMatrix(currentImage.height, currentImage.width);
    if (newPixels == NULL) return;

    // Matrix for Gaussian blur
    int kernel[5][5] = {
        {2, 4, 5, 4, 2},
        {4, 9, 12, 9, 4},
        {5, 12, 15, 12, 5},
        {4, 9, 12, 9, 4},
        {2, 4, 5, 4, 2}
    };
    int kernelSum = 159;

    for (int i = 2; i < currentImage.height - 2; i++) {
        for (int j = 2; j < currentImage.width - 2; j++) {
            int sum = 0;
            for (int ki = -2; ki <= 2; ki++) {
                for (int kj = -2; kj <= 2; kj++) {
                    sum += currentImage.pixels[i + ki][j + kj] * kernel[ki + 2][kj + 2];
                }
            }
            newPixels[i][j] = sum / kernelSum;
        }
    }

    // Copy old pixels to borders
    for(int i=0; i<currentImage.height; i++) {
        for(int j=0; j<currentImage.width; j++) {
             if(i < 2 || i >= currentImage.height-2 || j < 2 || j >= currentImage.width-2)
                newPixels[i][j] = currentImage.pixels[i][j];
        }
    }

    freeMatrix(currentImage.pixels, currentImage.height);
    currentImage.pixels = newPixels;
}

// 2. Non-Maximum Suppression
void nonMaxSuppression(int **magnitude, double **direction, int **output) {
    int rows = currentImage.height;
    int cols = currentImage.width;

    // Set borders to 0
    for(int i=0; i<rows; i++) for(int j=0; j<cols; j++) output[i][j] = 0;

    for (int i = 1; i < rows - 1; i++) {
        for (int j = 1; j < cols - 1; j++) {
            double angle = direction[i][j];
            if (angle < 0) angle += 180; // Make angle positive

            int q = 255;
            int r = 255;

            // Group angles into 4 directions
            if ((angle >= 0 && angle < 22.5) || (angle >= 157.5 && angle <= 180)) {
                // Direction 0: Check Left and Right
                q = magnitude[i][j+1];
                r = magnitude[i][j-1];
            }
            else if (angle >= 22.5 && angle < 67.5) {
                // Direction 45: Check Diagonals
                q = magnitude[i-1][j+1];
                r = magnitude[i+1][j-1];
            }
            else if (angle >= 67.5 && angle < 112.5) {
                // Direction 90: Check Up and Down
                q = magnitude[i-1][j];
                r = magnitude[i+1][j];
            }
            else if (angle >= 112.5 && angle < 157.5) {
                // Direction 135: Check other Diagonals
                q = magnitude[i-1][j-1];
                r = magnitude[i+1][j+1];
            }

            // Keep pixel if it is the biggest
            if (magnitude[i][j] >= q && magnitude[i][j] >= r)
                output[i][j] = magnitude[i][j];
            else
                output[i][j] = 0; // Else make it black
        }
    }
}

// 3. Hysteresis Thresholding
void hysteresisThresholding(int **nmsPixels, int lowThresh, int highThresh) {
    int rows = currentImage.height;
    int cols = currentImage.width;

    int **result = allocateMatrix(rows, cols);
    if (!result) return;

    // Clear
    for(int i=0; i<rows; i++) for(int j=0; j<cols; j++) result[i][j] = 0;

    // Part A: Check edge strength
    for (int i = 1; i < rows - 1; i++) {
        for (int j = 1; j < cols - 1; j++) {
            if (nmsPixels[i][j] >= highThresh) {
                result[i][j] = 255; // Very strong edge
            } else if (nmsPixels[i][j] >= lowThresh) {
                result[i][j] = 100; // Maybe an edge
            }
        }
    }

    // Part B: Connect edges
    // If weak edge touches strong edge, keep it
    int changed = 1;
    while(changed) {
        changed = 0;
        // Check from top to bottom
        for (int i = 1; i < rows - 1; i++) {
            for (int j = 1; j < cols - 1; j++) {
                if (result[i][j] == 100) {
                    // Check neighbors for strong edge
                    if (result[i-1][j-1]==255 || result[i-1][j]==255 || result[i-1][j+1]==255 ||
                        result[i][j-1]==255   ||                      result[i][j+1]==255 ||
                        result[i+1][j-1]==255 || result[i+1][j]==255 || result[i+1][j+1]==255) {

                        result[i][j] = 255;
                        changed = 1;
                    }
                }
            }
        }
        // Check from bottom to top
        if(changed) {
             for (int i = rows - 2; i > 0; i--) {
                for (int j = cols - 2; j > 0; j--) {
                    if (result[i][j] == 100) {
                         if (result[i-1][j-1]==255 || result[i-1][j]==255 || result[i-1][j+1]==255 ||
                            result[i][j-1]==255   ||                      result[i][j+1]==255 ||
                            result[i+1][j-1]==255 || result[i+1][j]==255 || result[i+1][j+1]==255) {

                            result[i][j] = 255;
                        }
                    }
                }
             }
        }
    }

    // Part C: Remove weak edges that are not connected
    for (int i = 0; i < rows; i++) {
        for (int j = 0; j < cols; j++) {
            if (result[i][j] != 255) result[i][j] = 0;
        }
    }

    // Save to main image
    freeMatrix(currentImage.pixels, rows);
    currentImage.pixels = result;
}