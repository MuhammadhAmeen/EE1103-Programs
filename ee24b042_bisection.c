#include <stdio.h>
#include <math.h>

double f(double x) {
    return -25 + 82 * x - 90 * pow(x, 2) + 44 * pow(x, 3) - 8 * pow(x, 4) + 0.7 * pow(x, 5);
}

void bisection(double xl, double xu, double epsilon) {
    double xr;

    if (xl >= xu) {
        printf("Error: Invalid input. xl must be less than xu.\n");
        return;
    }

    if (f(xl) * f(xu) >= 0) {
        printf("Error: The function must have opposite signs at xl and xu.\n");
        return;
    }

    while (fabs(xl - xu) / xl > epsilon) {
        xr = (xl + xu) / 2;

        if (f(xr) == 0) {
            printf("%.4f\n", xr);
            return;
        } else if (f(xr) * f(xl) < 0) {
            xu = xr;
        } else {
            xl = xr;
        }
    }

    printf("%.4f\n", xr);
}

int main(int argc, char **argv) {
    if (argc != 4) {
        printf("Usage: %s xl xu epsilon\n", argv[0]);
        return 1;
    }

    double xl = atof(argv[1]);
    double xu = atof(argv[2]);
    double epsilon = atof(argv[3]);

    bisection(xl, xu, epsilon);

    return 0;
}