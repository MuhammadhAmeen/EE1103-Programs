/*
    Developers: Muhammadh Ameen EE24B042, Gurukesav EE24B019, Vamsi EE24B014
    Purpose: Calculating Bit Error Rate and Visibility of single photon detector within a 32ns window using modulo-32.
    Input: File name
    Output: Visibility and BER(with and without guard bands)
    Credits: ChatGPT
    Comments: The usage of guard bands increased the visibility and decreased the BER indicating that it is beneficial to use guard bands. 
              100ps was a good enough choice as increasing the length of guard bands would increase visibility but there would be data loss while on the 
              other hand decreasing the guard bands would decrease the visibility.
*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NS_WINDOW 32000       // The experiment window is 32000 ps
#define BIN_SIZE 1000         // 1000 ps bins for C1, D1, C2
#define WINDOW_SIZE 3000      // 3000 ps window
#define GUARD_BAND 100      // 100 ps guard band

// Function to read timestamps from a CSV file and count them
int read_timestamps(const char *filename, double **timestamps) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        printf("Error: Unable to open file %s\n", filename);
        return -1;
    }

    int count = 0;
    char line[100];

    // Skip the first line (header)
    fgets(line, sizeof(line), file);

    // Count the number of lines (i.e., timestamps)
    while (fgets(line, sizeof(line), file)) {
        count++;
    }

    // Rewind to the start of the file and skip the header again
    rewind(file);
    fgets(line, sizeof(line), file);  // Skip the header line again

    // Allocate memory for the timestamps
    *timestamps = (double *)malloc(count * sizeof(double));

    // Read and extract the first column (timestamps)
    int i = 0;
    while (fgets(line, sizeof(line), file)) {
        char *token = strtok(line, ",");  // Get the first token (timestamp)
        (*timestamps)[i] = atof(token);   // Convert the token to double and store
        i++;
    }

    fclose(file);
    return count;
}

// Function to find the optimal 3 ns window with the most counts
int find_max_3ns_window(double *timestamps, int count, double *center) {
    int bin_counts[NS_WINDOW] = {0};

    // Step 1: Map all timestamps into the 32 ns window using modulo
    for (int i = 0; i < count; i++) {
        int bin = (int)(timestamps[i]) % NS_WINDOW;
        bin_counts[bin]++;
    }

    // Step 2: Find the center of the 3 ns window with the maximum counts
    int max_counts = 0;
    int max_center = 0;

    for (int i = 0; i < NS_WINDOW; i++) {
        int window_count = 0;
        // Calculate the counts in the 3 ns window starting at bin i
        for (int j = 0; j < WINDOW_SIZE; j++) {
            window_count += bin_counts[(i + j) % NS_WINDOW];
        }

        if (window_count > max_counts) {
            max_counts = window_count;
            max_center = i;
        }
    }

    *center = max_center;
    return max_counts;
}

// Function to estimate counts C1, D1, C2 and calculate BER and visibility
void estimate_bins_and_calculate(double *timestamps, int count, double center, 
                                 double *C1, double *D1, double *C2, double *BER, double *V1) {
    *C1 = *D1 = *C2 = 0;

    // Step 1: Divide the 3 ns window into 3 bins and count the clicks
    for (int i = 0; i < count; i++) {
        double ts_mod = (int)(timestamps[i]) % NS_WINDOW;
        double relative_time = ts_mod - center;
        if (relative_time < 0) {
            relative_time += NS_WINDOW;
        }

        // Identify which bin the timestamp falls into
        if (relative_time >= 0 && relative_time < BIN_SIZE) {
            (*C1)++;
        } else if (relative_time >= BIN_SIZE && relative_time < 2 * BIN_SIZE) {
            (*D1)++;
        } else if (relative_time >= 2 * BIN_SIZE && relative_time < 3 * BIN_SIZE) {
            (*C2)++;
        }
    }

    // Step 2: Calculate BER and visibility
    *BER = (*D1) / (*C1 + *D1 + *C2);
    *V1 = 1 - (*D1) / (*C1 + *C2);
}

// Function to estimate counts C1, D1, C2 and calculate BER and visibility (with guard bands)
void estimate_bins_and_calculate_with_guard(double *timestamps, int count, double center, 
                                            double *C1, double *D1, double *C2, double *BER, double *V1) {
    *C1 = *D1 = *C2 = 0;

    // Step 1: Divide the 3 ns window into 3 bins and count the clicks, skipping the guard bands
    for (int i = 0; i < count; i++) {
        double ts_mod = (int)(timestamps[i]) % NS_WINDOW;
        double relative_time = ts_mod - center;
        if (relative_time < 0) {
            relative_time += NS_WINDOW;
        }

        // Identify which bin the timestamp falls into, but discard those in the guard bands
        if (relative_time >= 0 && relative_time < BIN_SIZE - GUARD_BAND) {
            (*C1)++;
        } else if (relative_time >= BIN_SIZE + GUARD_BAND && relative_time < 2 * BIN_SIZE - GUARD_BAND) {
            (*D1)++;
        } else if (relative_time >= 2 * BIN_SIZE + GUARD_BAND && relative_time < 3 * BIN_SIZE) {
            (*C2)++;
        }
    }

    // Step 2: Calculate BER and visibility
    *BER = (*D1) / (*C1 + *D1 + *C2);
    *V1 = 1 - (*D1) / (*C1 + *C2);
}

int main(int argc, char *argv[]) {
    if (argc != 2) {
        printf("Usage: %s <datafile.csv>\n", argv[0]);
        return 1;
    }

    double *timestamps;
    int count = read_timestamps(argv[1], &timestamps);
    if (count < 0) {
        return 1;
    }

    double center;
    int max_counts = find_max_3ns_window(timestamps, count, &center);

    double C1, D1, C2, BER1, V1;
    estimate_bins_and_calculate(timestamps, count, center, &C1, &D1, &C2, &BER1, &V1);

    double C1_with_guard, D1_with_guard, C2_with_guard, BER2, V2;
    estimate_bins_and_calculate_with_guard(timestamps, count, center, &C1_with_guard, &D1_with_guard, &C2_with_guard, &BER2, &V2);
    printf("i, %.4f, %.4f, %4f, %4f\n",BER1, V1, BER2, V2);

    free(timestamps);
    return 0;
}
