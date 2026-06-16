// Name: Muhammadh Ameen
// Roll No: EE24B042
// Input: M(length of codeword) , N(Length of block of binary values)
// Output: rollnum, location, hamming distance
// Credits: Gemini AI

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

int hammingDistance(int *codeword, int *block, int M) {
    int distance = 0;
    for (int i = 0; i < M; i++) {
        if (codeword[i] != block[i]) {
            distance++;
        }
    }
    return distance;
}

int mpl(int *codeword, int *block, int M, int N, int *minDistance) {
    *minDistance = M + 1; 
    int mostProbableLocation = 0;

    for (int i = 0; i <= N - M; i++) {
        int distance = hammingDistance(codeword, &block[i], M);
        if (distance < *minDistance) {
            *minDistance = distance;
            mostProbableLocation = i + 1; 
        }
    }

    return mostProbableLocation;
}

int main(int argc, char **argv) {
    if (argc != 3) {
        printf("Usage: %s <codeword_length> <block_length>\n", argv[0]);
        return 1;
    }

    int M = atoi(argv[1]);
    int N = atoi(argv[2]);

    if (M <= 0 || N <= 0 || M > N) {
        printf("Invalid input: codeword length must be positive and less than or equal to block length.\n");
        return 1;
    }

    srand(time(NULL));

    int *codeword = (int *)malloc(M * sizeof(int));
    int *block = (int *)malloc(N * sizeof(int));

    if (codeword == NULL || block == NULL) {
        printf("Memory allocation failed.\n");
        return 1;
    }

    for (int i = 0; i < M; i++) {
        codeword[i] = rand() % 2;
    }

    for (int i = 0; i < N; i++) {
        block[i] = rand() % 2;
    }

    int minDistance;
    int location = mpl(codeword, block, M, N, &minDistance);

    printf("ee24b042, %d, %d",location,minDistance);

    free(codeword);
    free(block);

    return 0;
}
