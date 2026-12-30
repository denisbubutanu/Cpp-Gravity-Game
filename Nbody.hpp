#ifndef TWOBODY_HPP
#define TWOBODY_HPP
#include "System.hpp"

#include <valarray>

std::valarray<double> rhs_2Body(double t, std::valarray<double> yvec, System& sys);

#endif