#include <stdio.h>
#include <math.h>
#include <stdlib.h>

/* 
Name: Muhammadh Ameen
Roll number : EE24B042
Description : Finding the truncation errors in the mclaurin series of sine
Inputs : value to be in sine, number of terms in series
Outputs: Estimated value in truncated series , Difference in the truncated series and actual value of sine
 */

unsigned long long factorial(int n){
    unsigned long long factvalue = 1;
    for ( int i =2; i<=n ; i++){
        factvalue *= i;
    }
    return factvalue;
}



float truncsine(float x, int term){
    float truncseries = 0;
    for (int n=1; n<=term;n++){
        truncseries += (powf(x, 2*n -1)/factorial(2*n -1)) * powf(-1, n+1);
    }
    return truncseries;
}


int main(int argc , char *argv[]){
    if(argc != 3){
        printf("Enter like: %s [value in sine] [number of terms]", argv[0]);
        return 1;
    }
    float x = atof(argv[1]);
    int term = atoi(argv[2]);
    float diff;
    diff = truncsine(x,term) - sinf(x);
    printf("%.3f , %.3f \n", truncsine(x,term), diff);
    return 0;
}

/* 
Credits: Nithin G EE24B046 , Muhammadh Ameen EE24B042
Sources : Wikipedia (Mclaurin Series)*/


