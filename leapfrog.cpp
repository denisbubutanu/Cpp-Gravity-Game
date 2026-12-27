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
    current_state[3] += 0.5 * a0[3] * dt; // vx_s
    current_state[4] += 0.5 * a0[4] * dt; // vy_s
    current_state[5] += 0.5 * a0[5] * dt; // vz_s
    current_state[9] += 0.5 * a0[9] * dt; // vx_p
    current_state[10] += 0.5 * a0[10] * dt; // vy_p
    current_state[11] += 0.5 * a0[11] * dt; // vz_p

    current_state[0] += current_state[3] * dt; // x_s
    current_state[1] += current_state[4] * dt; // y_s
    current_state[2] += current_state[5] * dt; // z_s
    current_state[6] += current_state[9] * dt; // x_p
    current_state[7] += current_state[10] * dt; // y_p
    current_state[8] += current_state[11] * dt; // z_p

    std::valarray<double> a1 = rhs(t + dt, current_state, sys);
    current_state[3] += 0.5 * a1[3] * dt; // vx_s
    current_state[4] += 0.5 * a1[4] * dt; // vy_s
    current_state[5] += 0.5 * a1[5] * dt; // vz_s
    current_state[9] += 0.5 * a1[9] * dt; // vx_p
    current_state[10] += 0.5 * a1[10] * dt; // vy_p
    current_state[11] += 0.5 * a1[11] * dt; // vz_p

    return current_state;
}