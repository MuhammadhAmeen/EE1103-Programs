#include <stdio.h>
#include <stdlib.h>
#include <math.h>

/*
Name : Muhammadh Ameen
Roll Number: EE24B042
Aim : Learn the use of structures and generate an image of mandelbrot set
Inputs: Minimum {x,y} in the graph, Maximum {x,y} in the graph, Maximum iteration limit, Resolution of the pic along x-axis, Resolution of the pic along y-axis
Outputs: Image of the mandelbrot set with black points corresponding to the points outside the set.
Credits: Professor, ChatGPT, Youtube, Nithin G - EE24B046
*/

typedef struct {
    double real;
    double imag;
} Complex;

// Function to add two complex numbers
Complex add(Complex a, Complex b) {
    Complex result;
    result.real = a.real + b.real;
    result.imag = a.imag + b.imag;
    return result;
}

// Function to multiply two complex numbers
Complex multiply(Complex a, Complex b) {
    Complex result;
    result.real = a.real * b.real - a.imag * b.imag;
    result.imag = a.real * b.imag + a.imag * b.real;
    return result;
}

// Function to calculate the magnitude of a complex number
double magnitude(Complex a) {
    return sqrt(a.real * a.real + a.imag * a.imag);
}

// Mandelbrot iteration function to determine if a complex number is in the Mandelbrot set
int mandelbrot(Complex c, int maxIter) {
    Complex z = {0.0, 0.0};
    int iter = 0;
    while (magnitude(z) <= 2.0 && iter < maxIter) {
        z = add(multiply(z, z), c);
        iter++;
    }
    return iter;
}

// Function to generate the Mandelbrot set data and plot using Gnuplot
void generateMandelbrot(double xmin, double xmax, double ymin, double ymax, int maxIter, int xres, int yres, const char *filename) {
    FILE *gnuplotPipe = popen("gnuplot -persistent", "w");
    if (gnuplotPipe == NULL) {
        printf("Error: Unable to open pipe to Gnuplot\n");
        return;
    }

    // Set output to JPEG and customize the graph
    fprintf(gnuplotPipe, "set terminal jpeg size %d,%d\n", xres, yres);
    fprintf(gnuplotPipe, "set output '%s'\n", filename);
    fprintf(gnuplotPipe, "unset key\n"); // Remove legend/key
    fprintf(gnuplotPipe, "unset tics\n"); // Remove axis ticks
    fprintf(gnuplotPipe, "unset border\n"); // Remove graph borders

    // Use plot commands to plot data points in black and white
    fprintf(gnuplotPipe, "set palette defined (0 'black', 1 'white')\n");
    fprintf(gnuplotPipe, "plot '-' matrix with image\n");

    for (int y = 0; y < yres; y++) {
        for (int x = 0; x < xres; x++) {
            double real = xmin + (xmax - xmin) * x / (xres - 1);
            double imag = ymin + (ymax - ymin) * y / (yres - 1);
            Complex c = {real, imag};
            int iter = mandelbrot(c, maxIter);

            // Plot white for points inside the Mandelbrot set, black for those outside
            if (iter == maxIter) {
                fprintf(gnuplotPipe, "1 "); // White
            } else {
                fprintf(gnuplotPipe, "0 "); // Black
            }
        }
        fprintf(gnuplotPipe, "\n");
    }

    fprintf(gnuplotPipe, "e\n"); // End of data input
    fflush(gnuplotPipe);  // Flush commands to Gnuplot
    pclose(gnuplotPipe);  // Close the Gnuplot pipe
}

// Main program to parse command line arguments and generate the Mandelbrot set
int main(int argc, char **argv) {
    if (argc != 8) {
        printf("Usage: %s <xmin> <xmax> <ymin> <ymax> <maxiter> <xres> <out.jpg>\n", argv[0]);
        return 1;
    }

    double xmin = atof(argv[1]);
    double xmax = atof(argv[2]);
    double ymin = atof(argv[3]);
    double ymax = atof(argv[4]);
    int maxIter = atoi(argv[5]);
    int xres = atoi(argv[6]);
    const char *filename = argv[7];

    // Calculate y resolution based on the aspect ratio
    int yres = (int)(xres * (ymax - ymin) / (xmax - xmin));

    generateMandelbrot(xmin, xmax, ymin, ymax, maxIter, xres, yres, filename);

    return 0;
}
