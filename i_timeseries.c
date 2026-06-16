/*
Name: Muhammadh Ameen
Roll No: EE24B042
Inputs: Number of peaks, Time period, Width
Outputs: Average and Standard deviation of time period and width
Credits: Gemini AI, ChatGPT, Wikipedia, Gurukesav, Vamsi
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
#include <string.h>

#define PI_CONSTANT 3.141592653589793
#define SMOOTHING_WINDOW_SIZE 20
#define PEAK_DETECTION_THRESHOLD 0.4
#define MAX_DETECTABLE_PEAKS 100

// Function to compute standard deviation
double compute_standard_deviation(double *data, int length, double mean) {
    if (length <= 1) return 0.0; 

    double sum_of_squares = 0.0;
    for (int i = 0; i < length; i++) {
        sum_of_squares += (data[i] - mean) * (data[i] - mean);
    }
    return sqrt(sum_of_squares / length);
}

// Function to read time series data from a CSV file
double *read_time_series_file(const char *file_name, int *num_samples) {
    FILE *file_ptr = fopen(file_name, "r");
    if (!file_ptr) {
        perror("Error: Unable to open file");
        exit(1);
    }

    int allocation_size = 1000;
    double *time_series_data = malloc(allocation_size * sizeof(double)); 
    if (!time_series_data) {
        perror("Error: Memory allocation failed");
        fclose(file_ptr);
        exit(1);
    }

    int data_count = 0;
    size_t buffer_size = 1024;
    char *line_buffer = malloc(buffer_size * sizeof(char));
    if (!line_buffer) {
        perror("Error: Memory allocation for line buffer failed");
        fclose(file_ptr);
        free(time_series_data);
        exit(1);
    }

    while (getline(&line_buffer, &buffer_size, file_ptr) != -1) {
        if (strlen(line_buffer) <= 1) continue;

        char *value_token = strtok(line_buffer, ",");
        if (value_token != NULL) {
            value_token = strtok(NULL, ",");
            if (value_token != NULL) {
                time_series_data[data_count++] = atof(value_token);
            }
        }

        if (data_count >= allocation_size) {
            allocation_size *= 2;
            time_series_data = realloc(time_series_data, allocation_size * sizeof(double));
            if (!time_series_data) {
                perror("Error: Memory reallocation failed");
                free(line_buffer);
                fclose(file_ptr);
                exit(1);
            }
        }
    }

    fclose(file_ptr);
    free(line_buffer);
    *num_samples = data_count;
    return time_series_data;
}

// Function to calculate the moving average for smoothing
void calculate_moving_average(double data[], int length, double smoothed_data[]) {
    for (int i = 0; i < length; i++) {
        double sum = 0.0;
        int count = 0;

        for (int j = i - SMOOTHING_WINDOW_SIZE / 2; j <= i + SMOOTHING_WINDOW_SIZE / 2; j++) {
            if (j >= 0 && j < length) {
                sum += data[j];
                count++;
            }
        }
        smoothed_data[i] = sum / count;
    }
}

// Generate noise using Box-Muller transform
double generate_noise_signal() {
    double random_val1 = ((double)rand() / RAND_MAX);
    double random_val2 = ((double)rand() / RAND_MAX);
    return sqrt(-2 * log(random_val1)) * cos(2 * PI_CONSTANT * random_val2);
}

// Lorentzian function for peak generation
double lorentzian_peak_function(double time, double peak_width, double peak_location) {
    return (peak_width * peak_width) / ((time - peak_location) * (time - peak_location) + peak_width * peak_width);
}

// Lorentzian Peak structure
typedef struct {
    double location;
    double amplitude;
    double width;
} LorentzianPeak;

// Generate Lorentzian peaks with added noise
void generate_lorentzian_peaks(LorentzianPeak *peaks, int peak_count, double base_period, double base_width, double location_noise, double width_noise) {
    for (int i = 1; i <= peak_count; i++) {
        peaks[i - 1].location = i * base_period + generate_noise_signal() * location_noise;
        peaks[i - 1].amplitude = 1.0; // Set amplitude as 1.0 for simplicity
        peaks[i - 1].width = base_width + generate_noise_signal() * width_noise;
    }
}

// Convert index to time for the time series
double convert_index_to_time(int index, int total_points, double time_span) {
    return index * (time_span / total_points);
}

// Simulate time series with Lorentzian peaks and noise
void simulate_lorentzian_time_series(double *time_series, int total_points, double time_span, LorentzianPeak *peaks, int peak_count, double noise_level) {
    double time;
    for (int i = 0; i < total_points; i++) {
        time = convert_index_to_time(i, total_points, time_span);
        time_series[i] = 0.0;

        for (int j = 0; j < peak_count; j++) {
            time_series[i] += lorentzian_peak_function(time, peaks[j].width, peaks[j].location);
        }
        time_series[i] += generate_noise_signal() * noise_level;
    }
}

// Plot time series using Gnuplot
void plot_time_series_gnuplot(double *series, int series_length, char *graph_title) {
    FILE *gnuplot_pipe = popen("gnuplot -persistent", "w");

    if (gnuplot_pipe == NULL) {
        printf("Error: Unable to open Gnuplot pipe\n");
        return;
    }

    fprintf(gnuplot_pipe, "set title '%s'\n", graph_title);
    fprintf(gnuplot_pipe, "set xlabel 'Index'\n");
    fprintf(gnuplot_pipe, "set ylabel 'Value'\n");
    fprintf(gnuplot_pipe, "plot '-' with lines title 'Time Series'\n");

    for (int i = 0; i < series_length; i++) {
        fprintf(gnuplot_pipe, "%d %f\n", i, series[i]);
    }

    fprintf(gnuplot_pipe, "e\n");
    pclose(gnuplot_pipe);
}

// Find Half Width at Half Maximum (HWHM)
double calculate_hwhm(double smoothed_data[], int length, int peak_index, double peak_height) {
    double half_height = peak_height / 2.0;
    int left_index = peak_index, right_index = peak_index;

    while (left_index > 0 && smoothed_data[left_index] > half_height) left_index--;
    if (smoothed_data[left_index] <= half_height && left_index > 0) left_index++;

    while (right_index < length - 1 && smoothed_data[right_index] > half_height) right_index++;
    if (smoothed_data[right_index] <= half_height && right_index < length - 1) right_index--;

    return (right_index - left_index) / 2.0;
}

// Find peaks in smoothed data
int detect_peaks(double smoothed_data[], int length, LorentzianPeak peaks[], int max_peak_count, int total_points, double time_span) {
    int peak_counter = 0;

    for (int i = 1; i < length - 1; i++) {
        if (smoothed_data[i] > smoothed_data[i - 1] && smoothed_data[i] > smoothed_data[i + 1]) {
            if (smoothed_data[i] > PEAK_DETECTION_THRESHOLD) {
                double peak_time = convert_index_to_time(i, total_points, time_span);

                if (peak_counter == 0 || fabs(peaks[peak_counter - 1].location - peak_time) >= peaks[peak_counter - 1].width / 20) {
                    peaks[peak_counter].location = peak_time;
                    peaks[peak_counter].amplitude = smoothed_data[i];
                    peaks[peak_counter].width = convert_index_to_time(calculate_hwhm(smoothed_data, length, i, smoothed_data[i]), total_points, time_span);
                    peak_counter++;
                }
            }
        }
    }
    return peak_counter;
}

// Estimate average period (T) and width (a), and their standard deviations
void estimate_period_and_width(LorentzianPeak *peaks, int num_peaks, double *avg_period, double *std_period, double *avg_width, double *std_width) {
    double period_sum = 0.0, width_sum = 0.0;
    double *time_intervals = malloc((num_peaks - 1) * sizeof(double));

    if (!time_intervals) {
        fprintf(stderr, "Error: Memory allocation for time_intervals failed\n");
        exit(1);
    }

    for (int i = 1; i < num_peaks; i++) {
        double interval = peaks[i].location - peaks[i - 1].location;
        period_sum += interval;
        time_intervals[i - 1] = interval;
        width_sum += peaks[i].width;
    }

    *avg_period = period_sum / (num_peaks - 1);
    *avg_width = width_sum / num_peaks;

    *std_period = compute_standard_deviation(time_intervals, num_peaks - 1, *avg_period);
    *std_width = compute_standard_deviation(time_intervals, num_peaks, *avg_width);

    free(time_intervals);
}

int main() {
    srand(time(0));

    // Simulation parameters
    int total_points = 1000;
    double time_span = 100.0;
    double noise_level = 0.1;
    int peak_count = 5;
    double base_period = time_span / peak_count;
    double base_width = 2.0;
    double location_noise = 1.0;
    double width_noise = 0.5;

    // Allocate memory for time series and Lorentzian peaks
    double *time_series = malloc(total_points * sizeof(double));
    LorentzianPeak *peaks = malloc(MAX_DETECTABLE_PEAKS * sizeof(LorentzianPeak));
    
    if (!time_series || !peaks) {
        perror("Error: Memory allocation failed");
        return 1;
    }

    // Generate Lorentzian peaks with noise
    generate_lorentzian_peaks(peaks, peak_count, base_period, base_width, location_noise, width_noise);

    // Simulate time series data
    simulate_lorentzian_time_series(time_series, total_points, time_span, peaks, peak_count, noise_level);

    // Allocate memory for smoothed data
    double *smoothed_data = malloc(total_points * sizeof(double));
    calculate_moving_average(time_series, total_points, smoothed_data);

    // Detect peaks from smoothed data
    LorentzianPeak detected_peaks[MAX_DETECTABLE_PEAKS];
    int detected_peak_count = detect_peaks(smoothed_data, total_points, detected_peaks, MAX_DETECTABLE_PEAKS, total_points, time_span);

    // Estimate average period and width
    double avg_period, std_period, avg_width, std_width;
    estimate_period_and_width(detected_peaks, detected_peak_count, &avg_period, &std_period, &avg_width, &std_width);

    // Print the results
    printf("%f %f %f %f", avg_period, avg_width, std_period, std_width);
    // Free allocated memory
    free(time_series);
    free(smoothed_data);
    free(peaks);

    return 0;
}
