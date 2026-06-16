#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Name : Muhammadh Ameen
// Roll Number: ee24b042
// Inputs: M, N, P
// Outputs: rollnum, efficiency, M, N, P 
// Credits: Likhit ee24b035 , Manish ee24b036, Fahd ee24b016, Nithin ee24b046 

int hamming_dist(int *b, int *subarray, int bsize){
    int dist= 0;
    for (int i =0; i< bsize; i++){
        if (*(b+i) != *(subarray + i)){
            dist = dist +1;
        }
    }
    return dist;
}

void arraymod(int a, int *b, int asize, int bsize,int count){
    *count =0;
    for (int i =0; i< asize-bsize+1; i++){
        int subarray = (int *)malloc(bsize sizeof(int));
        for (int j=0; j<bsize; j++){
            *(subarray+j)= *(a+i+j);
        }
        if (hamming_dist(b, subarray,bsize)==0){
            *count = *count+1;
        }
        free(subarray);
    }
}

void shuffle(int P_max,int* subblocks){
    for (int i=0; i<P_max;i++){
        int k =rand()%P_max;
        int y = *(subblocks +i);
        *(subblocks +i)= *(subblocks +k);
        *(subblocks+k)= y;
    }
}

int main(int argc, char **argv){
    int asize, bsize,P_max;
    bsize = atoi(argv[1]);
    asize = atoi(argv[2]);
    P_max = asize/(3*bsize); 
    int p = atoi(argv[3]);
    if (p>P_max){
        printf("The number of subblocks with this %d is not possible.",p);
        return 0;
    }
    
    srand(time(NULL));
    int *subblocks;
    subblocks =(int *)malloc(P_max*sizeof(int));
    int *a, *b;
    a = (int *)malloc(asize*sizeof(int));
    b = (int *)malloc(bsize*sizeof(int));

    for (int i =0; i<=P_max;i++){
        *(subblocks+i)=i;
    }

    for (int i =0; i < asize; i++){
        *(a+i)=rand()%2;
    }

    for (int i =0; i < bsize; i++){
        *(b+i)=rand()%2;
    }

    for (int i=0;i<p;i++){
        int k = *(subblocks +i);
        for (int j=0; j<bsize; j++){
            *(a +k*bsize*3 +j) = *(b+j);
        }
  
    }



    int count;
    arraymod(a,b,asize,bsize,&count);
    double efficiency = (2*(double)count*(double)bsize/(double)asize);
    printf("ee24b046,%d,%d,%d,%.2f\n",bsize,asize,p,efficiency);

    free(a);
    free(b);
    free(subblocks);
    return 0;
}


