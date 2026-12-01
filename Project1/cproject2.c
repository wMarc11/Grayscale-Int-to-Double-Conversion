// Jehann Cedrick H. Abar, Marc Adrian V. Bobadilla		Section: S30B

#include <stdio.h>
#include <stdlib.h>  
#include <stdint.h>  // to use uint8_t which is unsigned 8-bit integer
#include <time.h>
#include <math.h>
#include <windows.h>

#define RUNS 30
#define TOLERANCE 1e-12		// tolerance for floating point comparison

extern void imgCvtGrayIntToDouble(
	const uint8_t *input,	// pointer to the original int pixel array
	double* output,			// pointer to the output double pixel array
	size_t count			// number of pixels in the image to convert
);

static double nowSeconds() {
	LARGE_INTEGER freq, count;

	QueryPerformanceFrequency(&freq);
	QueryPerformanceCounter(&count);

	return (double)count.QuadPart / freq.QuadPart;
}

static void printImage(int height, int width, const double* image) {
	for (int i = 0; i < height && i < 10; i++) {
		for (int j = 0; j < width && j < 10; j++) {
			printf("%.2f ", image[(size_t)i * width + j]);
		}
		printf("\n");
	}
}

static void checkOutput(const uint8_t* input, const double* output, size_t count) {
	size_t mismatches = 0;

	for (size_t i = 0; i < count; i++) {
		if (!(fabs(output[i] - input[i] / 255.0) <= TOLERANCE)) {
			mismatches++;
		}
	}

	if (mismatches == 0) {
		printf("Correctness: PASSED\n");
	}
	else {
		printf("Correctness: FAILED (%zu of %zu pixels)\n", mismatches, count);
	}
}

static void benchmark(int height, int width, int calls) {
	size_t count = (size_t)height * width;
	uint8_t *input = malloc(count * sizeof * input);
	double *output = malloc(count * sizeof * output);
	double total = 0.0;

	if (!input || !output) {
		printf("memory allocation failed\n");
		exit(EXIT_FAILURE);
	}

	for (size_t i = 0; i < count; i++) {
		input[i] = (uint8_t)(rand() % 256);
	}

	for (int run = 0; run < RUNS; run++) {

		double start = nowSeconds();

		for (int i = 0; i < calls; i++) {
			imgCvtGrayIntToDouble(input, output, count);
		}

		total += (nowSeconds() - start) / calls;
	}

	printf("\n%d x %d image\n", height, width);

	printf("Output (top-left 10x10):\n");
	printImage(height, width, output);

	printf("Average time (%d runs): %.9f seconds\n", RUNS, total / RUNS);
	checkOutput(input, output, count);

	free(input);
	free(output);
}

int main() {
	srand((unsigned int)time(NULL));

	printf("Grayscale int-to-double conversion\n");

	benchmark(10, 10, 100000);
	benchmark(100, 100, 1000);
	benchmark(1000, 1000, 10);

	return 0;
}