#include <iostream>
#include <cmath>
#include <valarray>
#include "definitions.hpp"
#include "rk4.hpp"
#include "System.hpp"
using namespace std;


// Runge-Kutta 4th order method
std::valarray<double> RungeKutta4(double t0,
                                  std::valarray<double> y0,
                                  double h,
                                  double tf,
                                  RhsFunc rhs, 
                                  System& sys) {
    double t = t0;
    std::valarray<double> y = y0;

    while (t < tf) {
        std::valarray<double> k1 = h * rhs(t, y, sys);
        std::valarray<double> k2 = h * rhs(t + h / 2.0, y + k1 / 2.0, sys);
        std::valarray<double> k3 = h * rhs(t + h / 2.0, y + k2 / 2.0, sys);
        std::valarray<double> k4 = h * rhs(t + h, y + k3, sys);

        y += (k1 + 2.0 * k2 + 2.0 * k3 + k4) / 6.0;
        t += h;
    }

    return y;
}


