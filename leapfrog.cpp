#include <iostream>
#include <cmath>
#include <valarray>
#include "definitions.hpp"
#include "leapfrog.hpp"
using namespace std;


// Leapfrog ODE Solver (Kick-Drift-Kick, single step of size `increment`)
std::valarray<double> Leapfrog(double t,
                                  std::valarray<double> current_state,
                                  double increment,
                                  [[maybe_unused]] double tf,
                                  RhsFunc rhs) {
    const double dt = increment;

    // 1. First half-kick at initial state
    std::valarray<double> a0 = rhs(t, current_state);
    current_state[2] += 0.5 * a0[2] * dt; // vx_s
    current_state[3] += 0.5 * a0[3] * dt; // vy_s
    current_state[6] += 0.5 * a0[6] * dt; // vx_p
    current_state[7] += 0.5 * a0[7] * dt; // vy_p

    // 2. Full drift using half-step velocities
    current_state[0] += current_state[2] * dt; // x_s
    current_state[1] += current_state[3] * dt; // y_s
    current_state[4] += current_state[6] * dt; // x_p
    current_state[5] += current_state[7] * dt; // y_p

    // 3. Second half-kick at drifted positions
    std::valarray<double> a1 = rhs(t + dt, current_state);
    current_state[2] += 0.5 * a1[2] * dt; // vx_s
    current_state[3] += 0.5 * a1[3] * dt; // vy_s
    current_state[6] += 0.5 * a1[6] * dt; // vx_p
    current_state[7] += 0.5 * a1[7] * dt; // vy_p

    return current_state;
}