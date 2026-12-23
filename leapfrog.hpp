#ifndef LEAPFROG_HPP
#define LEAPFROG_HPP
#include <valarray>

using RhsFunc = std::valarray<double>(*)(double, std::valarray<double>);

std::valarray<double> Leapfrog(double t0,
                                  std::valarray<double> y0,
                                  double h,
                                  double tf,
                                  RhsFunc rhs);

#endif