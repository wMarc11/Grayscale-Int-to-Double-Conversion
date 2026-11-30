#define _CRT_SECURE_NO_WARNINGS  // to avoid warnings about using scanf in Visual Studio  
#include <stdio.h>
#include <stdlib.h>  
#include <stdint.h>  // to use uint8_t which is unsigned 8-bit integer
#include <time.h>
#include <math.h>
#include <ctype.h>
#include <windows.h>

#define RUNS 30
#define TOLERANCE 1e-12		// tolerance for floating point comparison
#define MAX_PIXELS 1000000	// maximum number of pixels in the image

extern void imgCvtGrayIntToDouble(
	const uint8_t *input,	// pointer to the original int pixel array
	double* output,			// pointer to the output double pixel array
	size_t count			// number of pixels in the image to convert
);

// used to check the assembly output against a reference implementation
static void imgCvtReference(int height, int width, const uint8_t* input, double* output) {
	size_t count = (size_t)height * width;

	for (size_t i = 0; i < count; i++) {
		output[i] = input[i] / 255.0;
	}
}

static double nowSeconds() {
	LARGE_INTEGER freq, count;

	QueryPerformanceFrequency(&freq);
	QueryPerformanceCounter(&count);

	return (double)count.QuadPart / freq.QuadPart;
}

static void* allocOrExit(size_t count, size_t size) {
	void* ptr = malloc(count * size);

	if (!ptr) {
		fprintf(stderr, "memory allocation failed\n");
		exit(EXIT_FAILURE);
	}

	return ptr;
}

static int readInt(int lo, int hi)
{
	int c, value;

	do {
		c = getchar();
	} while (c != EOF && (isspace(c) || c == ','));

	if (c != EOF)
		ungetc(c, stdin);

	if (scanf("%d", &value) != 1 || value < lo || value > hi) {
		fprintf(stderr, "Error: expected an integer from %d to %d.\n", lo, hi);
		exit(EXIT_FAILURE);
	}

	c = getchar();
	if (c != EOF && !isspace(c) && c != ',') {
		fprintf(stderr, "Error: invalid character '%c' in input.\n", c);
		exit(EXIT_FAILURE);
	}

	return value;
}


static void printImage(int height, int width, const double* image) {
	for (int i = 0; i < height; i++) {
		for (int j = 0; j < width; j++) {
			printf("%.2f ", image[(size_t)i * width + j]);
		}
		printf("\n");
	}
}

static size_t countMismatches(int height, int width, const uint8_t* input, const double* output) {
	size_t count = (size_t)height * width;
	size_t mismatches = 0;
	double* expected = allocOrExit(count, sizeof * expected);

	imgCvtReference(height, width, input, expected);

	for (size_t i = 0; i < count; i++) {
		if (!(fabs(output[i] - expected[i]) <= TOLERANCE)) {
			if (mismatches < 5) {
				printf("mismatch at index %zu: expected %.12f, got %.12f\n", i, expected[i], output[i]);
			}
			mismatches++;
		}
	}

	free(expected);
	return mismatches;
}

static void printCheck(size_t bad, size_t total) {
	if (bad == 0) {
		printf("Correctness: PASSED\n");
	}
	else {
		printf("Correctness: FAILED (%zu mismatches out of %zu pixels)\n", bad, total);
	}
}

static void runManual(void) {
	printf("Enter image height and width: ");

	int height = readInt(1, 10000);
	int width = readInt(1, 10000);

	if ((long long)height * width > MAX_PIXELS) {
		fprintf(stderr, "image too large\n");
		exit(EXIT_FAILURE);
	}

	size_t count = (size_t)height * width;
	uint8_t* input = allocOrExit(count, sizeof * input);
	double* output = allocOrExit(count, sizeof * output);

	printf("Enter %zu pixel values (0-255):\n", count);

	for (size_t i = 0; i < count; i++) {
		input[i] = (uint8_t)readInt(0, 255);
	}

	imgCvtGrayIntToDouble(input, output, count);

	printf("Output: \n");
	printImage(height, width, output);
	printf("\n");
	printCheck(countMismatches(height, width, input, output), count);


	free(input);
	free(output);
}

static void benchmark(int height, int width, int calls) {
	size_t count = (size_t)height * width;
	uint8_t *input = allocOrExit(count, sizeof * input);
	double *output = allocOrExit(count, sizeof * output);
	double total = 0.0;

	for (size_t i = 0; i < count; i++) {
		input[i] = (uint8_t)(rand() % 256);
	}

	for (int run = 0; run < RUNS; run++) {
		double start = nowSeconds();

		for (int i = 0; i < calls; i++) {
			imgCvtGrayIntToDouble(input, output, count);
		}

		double time = (nowSeconds() - start) / calls;

		total += time;
	}

	printf("\nBenchmark results for %d x %d image (%zu pixels):\n", height, width, count);
	printf("	Average time: %.12f seconds\n", total / RUNS);
	printf("	");

	printCheck(countMismatches(height, width, input, output), count);

	free(input);
	free(output);	
}

int main() {
	srand((unsigned int)time(NULL));

	printf("Grayscale int-to-double conversion\n");
	printf("  1) Enter an image manually\n");
	printf("  2) Run performance test\n");
	printf("Choice: ");

	if (readInt(1, 2) == 1) {
		runManual();
	}
	else {
		benchmark(10, 10, 100000);
		benchmark(100, 100, 1000);
		benchmark(1000, 1000, 10);
	}

	return 0;
}