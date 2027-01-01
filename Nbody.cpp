#include <cassert>
#include <iostream>
#include <valarray>
#include <vector>
#include <cmath>
#include "definitions.hpp"
#include "Planet.hpp"
#include "Nbody.hpp"
#include <list>

using namespace std;

std::valarray<double> rhs_NBody([[maybe_unused]] double t, std::valarray<double> yvec, System& sys) {

    double x_star = yvec[0];
    double y_star = yvec[1];
    double z_star = yvec[2];

    std::valarray<double> rhs((sys.planetList.size() + 1) * 6);

    // sets up half of the rhs, the ones that are just the velocity
    for (std::size_t i = 0; i < (sys.planetList.size() + 1) * 6; i += 6) {
        rhs[i] = yvec[i + 3];
        rhs[i + 1] = yvec[i + 4];
        rhs[i + 2] = yvec[i + 5];
    }

    // sets up the star accelerations from the get-go
    int id = 6;
    for (Planet& planet : sys.planetList) {
        double dx = yvec[id] - x_star;
        double dy = yvec[id + 1] - y_star;
        double dz = yvec[id + 2] - z_star;
        double r = std::sqrt(dx * dx + dy * dy + dz * dz);
        rhs[3] += (G_SI / (r * r * r)) * planet.mass * dx;
        rhs[4] += (G_SI / (r * r * r)) * planet.mass * dy;
        rhs[5] += (G_SI / (r * r * r)) * planet.mass * dz;
        id += 6;
    }

    // sets up the initial entries for the planets as they feel just the pull of the star
    int idx = 6;
    for (Planet& current_planet : sys.planetList) {
        double dx = yvec[idx] - x_star;
        double dy = yvec[idx + 1] - y_star;
        double dz = yvec[idx + 2] - z_star;
        double r = std::sqrt(dx * dx + dy * dy + dz * dz);
        rhs[idx + 3] = -(G_SI / (r * r * r)) * sys.star_mass * dx;
        rhs[idx + 4] = -(G_SI / (r * r * r)) * sys.star_mass * dy;
        rhs[idx + 5] = -(G_SI / (r * r * r)) * sys.star_mass * dz;
        idx += 6;
    }

    // finishes setting up the acceleration of the planets as they feel the pull of all the other planets other than the star
    int i = 6;
    int j = 6;
    for (Planet& current_planet : sys.planetList) {
        for (Planet& next_planet : sys.planetList) {
            if (&current_planet == &next_planet) {
                j += 6;
                continue;
            }
            double dx = yvec[i] - yvec[j];
            double dy = yvec[i + 1] - yvec[j + 1];
            double dz = yvec[i + 2] - yvec[j + 2];
            double r = std::sqrt(dx * dx + dy * dy + dz * dz);
            rhs[i + 3] -= (G_SI / (r * r * r)) * next_planet.mass * dx;
            rhs[i + 4] -= (G_SI / (r * r * r)) * next_planet.mass * dy;
            rhs[i + 5] -= (G_SI / (r * r * r)) * next_planet.mass * dz;
            j += 6;
        }
        i += 6;
        j = 6;
    }
    return rhs;
}