#include <stdio.h>
#include <math.h>

double xl = 0.5;
double xu = 1;
double epsilon = 0.002;

double f(double x){
    return -25 + 82*x - 90*pow(x,2) + 44*pow(x,3) - 8*pow(x,4) + 0.7*pow(x,5);
}

void regula_falsi(){
    double xr;
    while (fabs((xl-xu)/xl)>epsilon){
        xr = (xl*f(xu)-xu*f(xl))/(f(xu)-f(xl));
        if (f(xr)==0){
            printf("The root is %f\n", xr);
            return;
        }else if(f(xr)*f(xl)<0){
            xu = xr;
        }else{
            xl = xr;
        }
    }
    printf("The root is %f\n", xr);
}

int main(){
    regula_falsi();
    return 0;
}
