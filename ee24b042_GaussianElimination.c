/*
Name: Muhammadh Ameen
Roll No: EE24B042
Purpose: Find the solution to a system of linear equations using Gaussian elimination
Credits: ChatGPT
Input: File name, number of variables
Output: Number of variables, Solutions
*/

#include <stdio.h>
#include <stdlib.h>
#include <math.h>

// Function for Gaussian Elimination
void gausselim(double **a, int n) {
    int i, j, k, maxRow;
    double factor;

    // Forward Elimination with Partial Pivoting
    for (i = 0; i < n; i++) {
        // Finding the coefficient with maximum value in the current column
        maxRow = i;
        for (k = i + 1; k < n; k++) {
            if (fabs(a[k][i]) > fabs(a[maxRow][i])) {
                maxRow = k;
            }
        }

        // Swap the current row with the row containing the largest coefficient in the column
        if (maxRow != i) {
            for (j = 0; j <= n; j++) {
                double temp = a[i][j];
                a[i][j] = a[maxRow][j];
                a[maxRow][j] = temp;
            }
        }

        // Check for zero pivot element and produce an error if it is detected
        if (fabs(a[i][i]) < 1e-12) {
            printf("Error: Division by zero detected. The system may not have a unique solution.\n");
            return;
        }

        // Elimination of elements below the pivot element in the current column
        for (k = i + 1; k < n; k++) {
            factor = a[k][i] / a[i][i];
            for (j = i; j <= n; j++) {
                a[k][j] -= factor * a[i][j];
            }
        }
    }

    // Back Substitution to find the values of the unknowns in the augmented matrix 
    double *x = (double *)malloc(n * sizeof(double));
    for (i = n - 1; i >= 0; i--) {
        x[i] = a[i][n];
        for (j = i + 1; j < n; j++) {
            x[i] -= a[i][j] * x[j];
        }
        x[i] /= a[i][i];
    }

    // Printing the solution of the system of linear equations 
    printf("N = %d\n", n);
    for (i = 0; i < n; i++) {
        printf("x%d = %.6lf\n", i + 1, x[i]);
    }

    free(x);
}

// Main function
int main(int argc, char *argv[]) {
    if (argc != 3) {
        printf("Usage: %s <filename> <N>\n", argv[0]);
        return 1;
    }

    // Parse the number of variables from command line
    int n = atoi(argv[2]);
    if (n <= 0) {
        printf("Invalid value for N.\n");
        return 1;
    }

    // Open the file provided as input
    FILE *file = fopen(argv[1], "r");
    if (file == NULL) {
        printf("Error: Could not open file %s\n", argv[1]);
        return 1;
    }

    // Dynamically allocate memory for the augmented matrix
    double **a = (double **)malloc(n * sizeof(double *));
    for (int i = 0; i < n; i++) {
        a[i] = (double *)malloc((n + 1) * sizeof(double));
    }

    // Read the augmented matrix from the file
    for (int i = 0; i < n; i++) {
        for (int j = 0; j <= n; j++) {
            if (fscanf(file, "%lf", &a[i][j]) != 1) {
                printf("Error: Invalid matrix format in file.\n");
                fclose(file);
                return 1;
            }
        }
    }

    fclose(file); // Close the file after reading

    // Calling the Gaussian Elimination function
    gausselim(a, n);

    // Free the dynamically allocated memory
    for (int i = 0; i < n; i++) {
        free(a[i]);
    }
    free(a);

    return 0;
}

