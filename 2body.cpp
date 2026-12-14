#include <cassert>
#include <iostream>
#include <valarray>
#include <vector>
#include <cmath>
#include "definitions.hpp"
#include "System.hpp"
#include "Planet.hpp"

using namespace std;


valarray<double>rhs_2Body(double t,valarray<double>yvec) {
    
    double x_s = yvec[0];
    double y_s = yvec[1];
    double vx_s = yvec[2];
    double vy_s = yvec[3];
    double x_p = yvec[4];
    double y_p = yvec[5];
    double vx_p = yvec[6];
    double vy_p = yvec[7];
    
    double dx = x_p - x_s;
    double dy = y_p - y_s;
    double r = sqrt(dx*dx + dy*dy);

    valarray<double> rhs(8);

    rhs[0] = vx_s;
    rhs[1] = vy_s;
    rhs[2] = (G_SI / (r*r*r)) * M_earth * (dx);
    rhs[3] = (G_SI / (r*r*r)) * M_earth * (dy);
    rhs[4] = vx_p;
    rhs[5] = vy_p;
    rhs[6] = -(G_SI / (r*r*r)) * M_sun * (dx);
    rhs[7] = -(G_SI / (r*r*r)) * M_sun * (dy);

    return rhs;

}


// Runge-Kutta 4th order method
valarray<double> RungeKutta4(double t0,
                             valarray<double> y0,
                             double h,
                             double tf) {
    double t = t0;
    valarray<double> y = y0;

    while (t < tf) {
        valarray<double> k1 = h * rhs_2Body(t, y);
        valarray<double> k2 = h * rhs_2Body(t + h / 2.0, y + k1 / 2.0);
        valarray<double> k3 = h * rhs_2Body(t + h / 2.0, y + k2 / 2.0);
        valarray<double> k4 = h * rhs_2Body(t + h, y + k3);

        // Update y using the weighted average of slopes
        y += (k1 + 2.0 * k2 + 2.0 * k3 + k4) / 6.0;

        // Move to the next step
        t += h;
    }

    return y;
}


int main(int argc, char* argv[]) {

    if (argc != 3) {
    return 1;
}

    double h = atof(argv[1]);
    int N = atoi(argv[2]);

    double t0 = 0.0;
    double tf = N * h;

    valarray<double> IC = {
        0.0, 0.0, 0.0, 0.0, 0.0, Y0_EARTH, VX0_EARTH, 0.0
    };


    for (int i = 0; i < N; i++) {
        cout << IC[4] << " " << IC[5] << endl;
        IC = RungeKutta4(t0, IC, h, t0 + h);

        t0 += h;
    }
    return 0;
}