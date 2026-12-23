#ifndef RK4_HPP
#define RK4_HPP
#include <valarray>

using RhsFunc = std::valarray<double>(*)(double, std::valarray<double>);

std::valarray<double> RungeKutta4(double t0,
                                  std::valarray<double> y0,
                                  double h,
                                  double tf,
                                  RhsFunc rhs);

#endif