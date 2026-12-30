#include <cassert>
#include <iostream>
#include <valarray>
#include <vector>
#include <cmath>
#include "definitions.hpp"
#include "Planet.hpp"
#include "2body.hpp"
#include <list>

using namespace std;

std::valarray<double> rhs_2Body([[maybe_unused]] double t, std::valarray<double> yvec, System& sys) {

    double x_star = yvec[0];
    double y_star = yvec[1];
    double z_star = yvec[2];
    double vx_star = yvec[3];
    double vy_star = yvec[4];
    double vz_star = yvec[5];

    string x_;
    string y_;
    string z_;
    string vx_;
    string vy_;
    string vz_;
    int i = 1;
/*
    for (Planet planet : sys.planetList) {
        x_ + planet.name = yvec[i + 5];
        y_ + planet.name = yvec[i + 6];
        z_ + planet.name = yvec[i + 7];
        vx_ + planet.name = yvec[i + 8];
        vy_ + planet.name = yvec[i + 9];
        vz_ + planet.name = yvec[i + 10];
        i += 6;
        if (i >= (((sys.planetList.size() + 1) * 6) - 10)) {
            break;
        }
    }
*/

    std::valarray<double> rhs((sys.planetList.size() + 1) * 6);

    for (int i = 0; i <= (sys.planetList.size() + 1) * 6; i += 6) {
        rhs[i] = yvec[i + 3];
        rhs[i + 1] = yvec[i + 4];
        rhs[i + 2] = yvec[i + 5];
    }

    for (Planet planet : sys.planetList) {
        double dx = planet.X[0]- x_star;
        double dy = planet.X[1] - y_star;
        double dz = planet.X[2] - z_star;
        double r = std::sqrt(dx * dx + dy * dy + dz * dz);
        rhs[3] += (G_SI / (r * r * r)) * planet.mass * dx;
        rhs[4] += (G_SI / (r * r * r)) * planet.mass * dy;
        rhs[5] += (G_SI / (r * r * r)) * planet.mass * dz;
    }


    for (int i = 9; i <= (sys.planetList.size() + 1) * 6; i += 6) {
        for (Planet planet : sys.planetList) {
            Planet current_planet = planet;
                double dx = current_planet.X[0]- x_star;
                double dy = current_planet.X[1] - y_star;
                double dz = current_planet.X[2] - z_star;
                double r = std::sqrt(dx * dx + dy * dy + dz * dz);
                rhs[i] = (G_SI / (r * r * r)) * current_planet.mass * dx;
                rhs[i + 1] = (G_SI / (r * r * r)) * current_planet.mass * dy;
                rhs[i + 2] = (G_SI / (r * r * r)) * current_planet.mass * dz;
                
                for (Planet planet : sys.planetList) {
                    double dx = current_planet.X[0]- planet.X[0];
                    double dy = current_planet.X[1] - planet.X[1];
                    double dz = current_planet.X[2] - planet.X[2];
                    double r = std::sqrt(dx * dx + dy * dy + dz * dz);
                    if (r == 0) {
                        rhs[i] += 0;
                        rhs[i + 1] += 0;
                        rhs[i + 2] += 0;
                    }
                    rhs[i] += (G_SI / (r * r * r)) * planet.mass * dx;
                    rhs[i + 1] += (G_SI / (r * r * r)) * planet.mass * dy;
                    rhs[i + 2] += (G_SI / (r * r * r)) * planet.mass * dz;
                }
            }
        }
    return rhs;
}