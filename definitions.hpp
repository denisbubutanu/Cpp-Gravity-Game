#ifndef definitions_HPP
#define definitions_HPP

#include <cassert>
#include <iostream>
#include <valarray>
#include <vector>
#include <cmath>

using namespace std;

namespace my_math {

    template <typename T>
    inline auto safe_log10(T x) {
        if (x <= static_cast<T>(0)) {
            return static_cast<decltype(std::log10(x))>(0);
        }
        return std::log10(x);
    }
}

/* Definitions of constants */
 
// Solar mass in kg
#define M_sun (1.989E+30)
// Solar radius in m
#define R_sun (6.957E+8)
// Solar temperature in K
#define T_sun (5775.0)
// Newton's constant in SI units (m^3/kg/s^2)
#define G_SI (6.67430E-11)
// Astronomical Units (AU) in meters
#define AU_IN_M (149597870700.0)

// Mercury's radius in meters
#define R_mercury (2.440E+6)
// Mercury's mass in kg
#define M_mercury (3.301E+23)
// Mercury's orbital radius in m
#define OR_mercury (5.791E+10)

// Venus's radius in meters
#define R_venus (6.052E+6)
// Venus's mass in kg
#define M_venus (4.867E+24)
// Venus's orbital radius in m
#define OR_venus (1.082E+11)

// Earth's radius in meters
#define R_earth (6.371E+6)
// Earth's mass in kg
#define M_earth (5.972E+24)
// Earth's orbital radius in m
#define OR_earth (1.496E+11)

// Mars's radius in meters
#define R_mars (3.390E+6)
// Mars' mass in kg
#define M_mars (6.417E+23)
// Mars's orbital radius in m
#define OR_mars (2.280E+11)

// Jupiter's radius in meters
#define R_jupiter (6.991E+7)
// Jupiter's mass in kg
#define M_jupiter (1.898E+27)
// Jupiter's orbital radius in m
#define OR_jupiter (7.785E+11)

// Saturn's radius in meters
#define R_saturn (5.923E+7)
// Saturn's mass in kg
#define M_saturn (5.683E+26)
// Saturn's orbital radius in m
#define OR_saturn (1.434E+12)

// Uranus's radius in meters
#define R_uranus (2.536E+7)
// Uranus's mass in kg
#define M_uranus (8.681E+25)
// Uranus's orbital radius in m
#define OR_uranus (2.871E+12)

// Neptune's radius in meters
#define R_neptune (2.462E+7)
// Neptune's mass in kg
#define M_neptune (1.024E+26)
// Neptune's orbital radius in m
#define OR_neptune (4.515E+12)


const double Y0_EARTH = AU_IN_M;
const double VX0_EARTH = 29789.1;
const double X0_JUP = 0.0;
const double Y0_JUP = -OR_jupiter;
const double VX0_JUP = 0.0;
const double VY0_JUP = -13058.4;


/* Function prototypes */

void print_valarray(const std::valarray<double>& v);

/* Functions for numerical interpolation */
int locate(valarray<double>& xi, double x, bool uniform=true);
double Lagrange_Nk(int k, valarray<double>& xi, double x);
double Lagrange_N(valarray<double>& xi, valarray<double>& yi, double x);
valarray<double> interp_coeffs(const valarray<double>& xi, const valarray<double>& yi);
double poly_eval(const valarray<double>& coeffs, const valarray<double>& xi, double x);

/* Functions for numerical integration */
double nintegrate1D(valarray<double> fi, double h, int NCpoints=2);
double nintegrate1D(double a, double b, double (*func) (double x) , size_t N, int NCpoints);

/* Functions for the root-finder */
int bisection(double &xi, double a0, double b0, int Nmax, double TOL);
double f(double x);

double d_HZ_inner(double starLum, double starTemp, double planetMass);
double d_HZ_outer(double starLum, double starTemp, double planetMass);
bool is_habitable(double starLum, double starTemp, double planetMass, double orbitalRadius);

/* Functions for the ODE solver */
void printVec(const valarray<double> v);
valarray<double> rhs(double t, const valarray<double> yvec);
valarray<double> rhs2Body(double t, const valarray<double> yvec);
valarray<double> rhsNBody(double t, const valarray<double> yvec);
valarray<double> RungeKutta4(double t0, valarray<double> y0, double h, double tf);

#endif
