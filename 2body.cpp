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


std::valarray<double> rhs_2Body([[maybe_unused]] double t, std::valarray<double> yvec) {
    double x_s = yvec[0];
    double y_s = yvec[1];
    double z_s = yvec[2];
    double vx_s = yvec[3];
    double vy_s = yvec[4];
    double vz_s = yvec[5];
    double x_p = yvec[6];
    double y_p = yvec[7];
    double z_p = yvec[8];
    double vx_p = yvec[9];
    double vy_p = yvec[10];
    double vz_p = yvec[11];

    double dx = x_p - x_s;
    double dy = y_p - y_s;
    double dz = z_p - z_s;
    double r = std::sqrt(dx * dx + dy * dy + dz * dz);

    std::valarray<double> rhs(12);
    rhs[0] = vx_s;
    rhs[1] = vy_s;
    rhs[2] = vz_s;
    rhs[3] = (G_SI / (r * r * r)) * M_earth * dx;
    rhs[4] = (G_SI / (r * r * r)) * M_earth * dy;
    rhs[5] = (G_SI / (r * r * r)) * M_earth * dz;
    rhs[6] = vx_p;
    rhs[7] = vy_p;
    rhs[8] = vz_p;
    rhs[9] = -(G_SI / (r * r * r)) * M_sun * dx;
    rhs[10] = -(G_SI / (r * r * r)) * M_sun * dy;
    rhs[11] = -(G_SI / (r * r * r)) * M_sun * dz;

    return rhs;
}