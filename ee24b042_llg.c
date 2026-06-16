/*
Name : Muhammadh Ameen
Roll Number : EE24B042
Inputs:start theta, stop theta, alpha value, time step
Outputs: alpha value, Rms value, switching time
Credits: Mallinson's paper, Nithin G EE24B042
 */

//Importing the libraries
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <math.h>

//Defining macros
#define H 0.1
#define gyro 8.8*(powf(10,10))

//Defining the value of sin(theta), that will be neccessary in the later period
double special_value(double start_theta, double t, double damp){
    double L;
    L = tan(start_theta/2)*exp((damp*H*gyro)/(1+damp*damp)*t);
    return L;
}

//Defining the differential values of phi
double differential_value_phi(double damp){
    double phi_diff;
    phi_diff = (gyro*H)/(1+ damp*damp);
    return phi_diff;
}

//Defining the differential values of theta
double differential_value_theta(double start_theta, double t, double damp){
    double theta_diff;
    theta_diff = (2*gyro*H*damp*special_value(start_theta, t, damp))/((1+ damp*damp)*(1+ special_value(start_theta, t, damp)*special_value(start_theta, t, damp)));
    return theta_diff;
}

//Defining the differential values of x
double differential_value_x(double start_theta, double t, double damp){
    double x_diff;
    x_diff = (2*gyro*H*special_value(start_theta, t, damp))*sin(differential_value_phi(damp)*t)/((1+ special_value(start_theta, t, damp)*special_value(start_theta, t, damp))) - ((2*damp*gyro*H*(special_value(start_theta, t, damp))*(cos(differential_value_phi(damp)*t)))*(1- powf(special_value(start_theta, t, damp),2))/(powf((1+ special_value(start_theta, t, damp)*special_value(start_theta, t, damp)),2)));
    return x_diff;
}

//Defining the differential values of y
double differential_value_y(double start_theta, double t, double damp){
    double y_diff;
    y_diff = -(gyro*H*2*special_value(start_theta, t, damp)*cos(differential_value_phi(damp)*t)/(1+ special_value(start_theta, t, damp)*special_value(start_theta, t, damp))) - ((2*damp*gyro*H*(special_value(start_theta, t, damp))*(sin(differential_value_phi(damp)*t)))*(1- powf(special_value(start_theta, t, damp),2))/(powf((1+ special_value(start_theta, t, damp)*special_value(start_theta, t,damp)),2)));
    return y_diff;
}

//Defining the differential values of z
double differential_value_z(double start_theta, double t, double damp){
    double z_diff;
    z_diff = gyro*damp*H*powf(2*special_value(start_theta, t, damp)/(1+ special_value(start_theta, t, damp)*special_value(start_theta, t, damp)),2);
    return z_diff;
}

//Defining the heun method for theta
double heun_theta(double theta, double phi, double step, double start_theta,double t, double damp){
    double theta_t;
    theta_t = theta + ((differential_value_theta(start_theta, t, damp) + differential_value_theta(start_theta, t+ step, damp))/2)*step;
    return theta_t;
}

//Defining the heun method for phi
double heun_phi(double step, double phi, double damp){
    double phi_t;
    phi_t = phi + differential_value_phi(damp)*step;
    return phi_t;
}

//Defining the heun method for x
double heun_x(double start_theta, double step, double t, double x, double damp){
    double x_t;
    x_t = x + ((differential_value_x(start_theta, t, damp) + differential_value_x(start_theta, t+ step, damp))/2)*step;
    return x_t;
}

//Defining the heun method for y
double heun_y(double start_theta, double step, double t, double y, double damp){
    double y_t;
    y_t = y + ((differential_value_y(start_theta, t, damp) + differential_value_y(start_theta, t+ step, damp))/2)*step;
    return y_t;
}

//Defining the heun method for z
double heun_z(double start_theta, double step, double t, double z, double damp){
    double z_t;
    z_t = z + ((differential_value_z(start_theta, t, damp) + differential_value_z(start_theta, t+ step, damp))/2)*step;
    return z_t;
}

//Defining the main function
int main(int argc, char **argv){
    if (argc != 5){
        printf("Incorrect number of arguments\n");//Checking if the number of arguments are correct
        return 0;
    }

    //Defining the file pointers
    FILE *fp1 = fopen("theta_data.txt", "w");
    FILE *fp2 = fopen("phi_data.txt", "w");
    FILE *fp3 = fopen("cartesian_data.txt", "w");
    FILE *fp4 = fopen("spherical_data.txt", "w");

    //Defining the variables
    double start_theta = atof(argv[1])*(3.14/180);
    double stop_theta = atof(argv[2])*(3.14/180);
    double damp = atof(argv[3]);
    double step = atof(argv[4])*(powf(10,-9));
    double theta = start_theta;
    double phi = 0;
    double t = 0;
    double x = 0;
    double y = 0;
    double z = 0;
    double sum = 0;
    double i =0;

    //Executing all the heun methods and calculating the error by rms formula
    while (theta<stop_theta){

        //Defining the values of theta and phi
        theta = heun_theta(theta, phi, step, start_theta, t, damp);
        phi = heun_phi(step, phi, damp);

        //Defining the values of the cartesian coordinates
        x = heun_x(start_theta, step, t, x, damp);
        y = heun_y(start_theta, step, t, y, damp);
        z = heun_z(start_theta, step, t, z, damp);

        //Defining the values of the spherical coordinates
        double x_value = 100*sinf(theta)*cosf(phi);
        double y_value = 100*sinf(theta)*sinf(phi);
        double z_value = 100*cosf(theta);

        //Calculating the square of the values
        sum = powf((100-(100*sqrtf(powf(x,2) + powf(y,2) + powf(z-1,2)))),2) + sum;

        //Writing the data in the files
        fprintf(fp3,"%lf, %lf, %lf\n",100*x, 100*y, 100*z-100);
        fprintf(fp4,"%lf, %lf, %lf\n",x_value, y_value, z_value);
        fprintf(fp1,"%lf, %lf\n", theta,t*powf(10,9));
        fprintf(fp2,"%lf, %lf\n",phi, t*powf(10,9));

        //Updating the variables t and i
        t = t + step;
        i = i+1;
    }

    //Calculating the rms
    double rms = sqrt(sum/i);

    //Printing the values
    printf("%lf %lf %lf\n", damp, rms, t*powf(10,9));

    //Closing the files
    fclose(fp1);
    fclose(fp2);
    fclose(fp3);
    fclose(fp4);

    //Returning 0
    return 0;
}