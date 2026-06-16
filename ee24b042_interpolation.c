#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*
Developer: Ameen , EE24B042
Inputs : order, x_start, x_end, x0
Outputs: f(x0), n(x0), l(x0)
Date : 4/10/24
*/

// Function to evaluate y = 1 / (1 + 25 * x^2)
double polyval(double x) {
    return 1.0 / (1.0 + 25.0 * x * x);
}

// Function to compute divided differences using a 2D array
void compute_divided_differences(double *x, double *y, double **div_diff, int n) {
    // Copy the y values into the first column of divided differences
    for (int i = 0; i < n; i++) {
        div_diff[i][0] = y[i];
    }

    // Calculate divided differences for each order
    for (int j = 1; j < n; j++) {
        for (int i = 0; i < n - j; i++) {
            div_diff[i][j] = (div_diff[i + 1][j - 1] - div_diff[i][j - 1]) / (x[i + j] - x[i]);
        }
    }
}

// Function to compute the Newton Polynomial using divided differences
double newton_polynomial(double *x, double **div_diff, int n, double x0) {
    double result = div_diff[0][0]; // Start with the first divided difference (constant term)
    double term = 1.0;

    // Compute the Newton interpolation
    for (int i = 1; i < n; i++) {
        term *= (x0 - x[i - 1]);
        result += div_diff[0][i] * term;
    }

    return result;
}

// Function to compute the Lagrange Polynomial
double lagrange_polynomial(double *x, double *y, int n, double x0) {
    double result = 0.0;

    for (int i = 0; i < n; i++) {
        double l_i = 1.0;
        for (int j = 0; j < n; j++) {
            if (j != i) {
                l_i *= (x0 - x[j]) / (x[i] - x[j]);
            }
        }
        result += y[i] * l_i;
    }

    return result;
}

int main(int argc, char **argv) {
    if (argc != 5) {
        printf("Enter exactly 4 arguments: polyorder, xstart, xend, and x0\n");
        return 1;
    }

    // Parsing inputs
    int polyorder = atoi(argv[1]);
    double xstart = atof(argv[2]);
    double xend = atof(argv[3]);
    double x0 = atof(argv[4]);

    // Validate input parameters
    if (polyorder < 1 || xstart >= xend) {
        printf("Invalid input parameters.\n");
        return 1;
    }

    // Allocating memory for point_sets and value_sets
    double *point_sets = (double *)malloc((polyorder + 1) * sizeof(double));
    double *value_sets = (double *)malloc((polyorder + 1) * sizeof(double));

    // Allocating memory for the divided differences table (2D matrix)
    double **divided_diff = (double **)malloc((polyorder + 1) * sizeof(double *));
    for (int i = 0; i <= polyorder; i++) {
        divided_diff[i] = (double *)malloc((polyorder + 1) * sizeof(double));
    }

    // Generating the points and function values
    double mini_interval = (xend - xstart) / polyorder;
    for (int i = 0; i <= polyorder; i++) {
        point_sets[i] = xstart + mini_interval * i;
        value_sets[i] = polyval(point_sets[i]);
    }

    // Calculate divided differences (using a 2D matrix)
    compute_divided_differences(point_sets, value_sets, divided_diff, polyorder + 1);

    // Compute Newton Polynomial for x0
    double newton_result = newton_polynomial(point_sets, divided_diff, polyorder + 1, x0);

    // Compute Lagrange Polynomial for x0
    double lagrange_result = lagrange_polynomial(point_sets, value_sets, polyorder + 1, x0);

    // Output the results
    printf("%.5f %.5f %.5f\n", polyval(x0), newton_result, lagrange_result);

    // Free allocated memory
    for (int i = 0; i <= polyorder; i++) {
        free(divided_diff[i]);
    }
    free(divided_diff);
    free(point_sets);
    free(value_sets);

    return 0;
}

/*Credits: Nithin ee24b046, Muhammed ameen : ee24b042*/
