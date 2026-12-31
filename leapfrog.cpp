#include <iostream>
#include <cmath>
#include <valarray>
#include "definitions.hpp"
#include "leapfrog.hpp"
#include "System.hpp"
using namespace std;

std::valarray<double> Leapfrog(double t,
                                  std::valarray<double> current_state,
                                  double increment,
                                  [[maybe_unused]] double tf,
                                  RhsFunc rhs, 
                                  System& sys) {
    const double dt = increment;

    std::valarray<double> a0 = rhs(t, current_state, sys);

    // calculating the velocity half-step, starting with the star
    current_state[3] += 0.5 * a0[3] * dt; // vx_s
    current_state[4] += 0.5 * a0[4] * dt; // vy_s
    current_state[5] += 0.5 * a0[5] * dt; // vz_s
    for (std::size_t i = 9; i < a0.size(); i += 6) {
        current_state[i] += 0.5 * a0[i] * dt; // general v_1/2i for all the planets' x velocities
        current_state[i + 1] += 0.5 * a0[i + 1] * dt; // general v_1/2i for all the planets' y velocities
        current_state[i + 2] += 0.5 * a0[i + 2] * dt; // general v_1/2i for all the planets' z velocities
    }


    // calculating the position full-step
    for (std::size_t i = 0; i < a0.size() - 5; i += 6) {
        current_state[i] += current_state[i + 3] * dt; // general x_i for all planets
        current_state[i + 1] += current_state[i + 4] * dt; // general y_i for all planets
        current_state[i + 2] += current_state[i + 5] * dt;// general z_i for all planets
    }


    // calculating the velocity full-step, starting with the star
    std::valarray<double> a1 = rhs(t + dt, current_state, sys);

    current_state[3] += 0.5 * a1[3] * dt; // vx_s
    current_state[4] += 0.5 * a1[4] * dt; // vy_s
    current_state[5] += 0.5 * a1[5] * dt; // vz_s
    for (std::size_t i = 9; i < a0.size(); i += 6) {
        current_state[i] += 0.5 * a1[i] * dt; // general v_i for all the planets' x velocities
        current_state[i + 1] += 0.5 * a1[i + 1] * dt; // general v_i for all the planets' y velocities
        current_state[i + 2] += 0.5 * a1[i + 2] * dt; // general v_i for all the planets' z velocities
        }

    return current_state;
}