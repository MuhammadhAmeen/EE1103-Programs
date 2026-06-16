#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>
/* 
Name: Muhammadh Ameen
Roll number : EE24B042
Description : Generating the set of random numbers from a normal distribution using box muller transformation
Inputs : Set of numbers, mean , stdev
Outputs: Number of values within the given range.
 */

void box_muller(float *z0, float *z1) {
    float u1, u2, w, mult;
    
    do {
        u1 = 2.0 * rand() / RAND_MAX - 1.0;
        u2 = 2.0 * rand() / RAND_MAX - 1.0;
        w = u1 * u1 + u2 * u2;
    } while (w >= 1.0 || w == 0.0);
    
    mult = sqrt(-2.0 * log(w) / w);
    
    *z0 = u1 * mult;
    *z1 = u2 * mult;
}

int main(int argc, char *argv[]) {
    if (argc != 4) {
        printf("Usage: %s N mean stdev\n", argv[0]);
        return 1;
    }
    
    int N = atoi(argv[1]);
    float mean = atof(argv[2]);
    float stdev = atof(argv[3]);
    
    if (N <= 0 || N > 10000) {
        printf("N must be between 1 and 10000.\n");
        return 1;
    }

    srand((unsigned int)time(NULL));

    int count1sd = 0;
    int count2sd = 0;
    int count3sd = 0;
    
    for (int i = 0; i < N / 2; ++i) {
        float z0, z1;
        box_muller(&z0, &z1);
        
        float x0 = mean + z0 * stdev;
        float x1 = mean + z1 * stdev;
        
        if (fabs(x0 - mean) <= stdev) count1sd++;
        if (fabs(x0 - mean) <= 2 * stdev) count2sd++;
        if (fabs(x0 - mean) <= 3 * stdev) count3sd++;
        
        if (fabs(x1 - mean) <= stdev) count1sd++;
        if (fabs(x1 - mean) <= 2 * stdev) count2sd++;
        if (fabs(x1 - mean) <= 3 * stdev) count3sd++;
    }
    
    printf("%d, %d, %d\n", count1sd, count2sd, count3sd);
    return 0;
}

/* credits : Muhammadh Ameen 042, Nithin G 046
