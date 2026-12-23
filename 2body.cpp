#include <cassert>
#include <iostream>
#include <valarray>
#include <vector>
#include <cmath>
#include "definitions.hpp"
#include "System.hpp"
#include "Planet.hpp"
#include "2body.hpp"
using namespace std;


std::valarray<double> rhs_2Body([[mayhaps_unused]] double t, std::valarray<double> yvec) {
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
    double r = std::sqrt(dx * dx + dy * dy);

    std::valarray<double> rhs(8);
    rhs[0] = vx_s;
    rhs[1] = vy_s;
    rhs[2] = (G_SI / (r * r * r)) * M_earth * dx;
    rhs[3] = (G_SI / (r * r * r)) * M_earth * dy;
    rhs[4] = vx_p;
    rhs[5] = vy_p;
    rhs[6] = -(G_SI / (r * r * r)) * M_sun * dx;
    rhs[7] = -(G_SI / (r * r * r)) * M_sun * dy;

    return rhs;
}