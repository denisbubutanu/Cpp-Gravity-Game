#ifndef definitions_HPP
#define definitions_HPP

#include <cassert>
#include <iostream>
#include <valarray>
#include <vector>
#include <cmath>

struct System;

using namespace std;
/* Definitions of constants */

// Solar mass in kg
#define M_sun (1.989E+30)
// Solar radius in m
#define R_sun (6.957E+8)
// Solar temperature in K
#define T_sun (5775.0)
// Solar luminosity in watts
#define L_sun (3.828E+26)
// Newton's constant in SI units (m^3/kg/s^2)
#define G_SI (6.67430E-11)
// Astronomical Units (AU) in meters
#define AU_IN_M (149597870700.0)

/*
Note, the values of the orbital radii and speeds around the Sun 
below have been taken at the perihelion of the orbit. Also note 
that the orbital inclination relative to the Sun's equator
has been taken in radians.
*/

// Mercury's radius in meters
#define R_mercury (2.440E+6)
// Mercury's mass in kg
#define M_mercury (3.301E+23)
// Mercury's orbital radius in m
#define OR_mercury (4.60E+10)
// Mercury's speed around the Sun
#define VXO_mercury (58970)
// Mercury's orbital inclination
#define OI_mercury (0.0590)

// Venus' radius in meters
#define R_venus (6.052E+6)
// Venus' mass in kg
#define M_venus (4.867E+24)
// Venus' orbital radius in m
#define OR_venus (1.075E+11)
// Venus' speed around the Sun
#define VXO_venus (35260)
// Venus' orbital inclination
#define OI_venus (0.0674)

// Earth's radius in meters
#define R_earth (6.371E+6)
// Earth's mass in kg
#define M_earth (5.972E+24)
// Earth's orbital radius in m
#define OR_earth (1.471E+11)
// Earth's speed around the Sun
#define VXO_earth (30300)
// Earth' orbital inclination
#define OI_earth (0.1253)

// Mars' radius in meters
#define R_mars (3.390E+6)
// Mars' mass in kg
#define M_mars (6.417E+23)
// Mars' orbital radius in m
#define OR_mars (2.067E+11)
// Mars' speed around the Sun
#define VXO_mars (26500)
// Mars' orbital inclination
#define OI_mars (0.0970)

// Jupiter's radius in meters
#define R_jupiter (6.991E+7)
// Jupiter's mass in kg
#define M_jupiter (1.898E+27)
// Jupiter's orbital radius in m
#define OR_jupiter (7.406E+11)
// Jupiter's speed around the Sun
#define VXO_jupiter (13720)
// Jupiter's orbital inclination
#define OI_jupiter (0.106)


// Saturn's radius in meters
#define R_saturn (5.923E+7)
// Saturn's mass in kg
#define M_saturn (5.683E+26)
// Saturn's orbital radius in m
#define OR_saturn (1.358E+12)
// Saturn's speed around the Sun
#define VXO_saturn (10140)
// Saturn's orbital inclination
#define OI_saturn (0.0961)

// Uranus's radius in meters
#define R_uranus (2.536E+7)
// Uranus's mass in kg
#define M_uranus (8.681E+25)
// Uranus's orbital radius in m
#define OR_uranus (2.733E+12)
// Uranus's speed around the Sun
#define VXO_uranus (7130)
// Uranus's orbital inclination
#define OI_uranus (0.113)

// Neptune's radius in meters
#define R_neptune (2.462E+7)
// Neptune's mass in kg
#define M_neptune (1.024E+26)
// Neptune's orbital radius in m
#define OR_neptune (4.471E+12)
// Neptune's speed around the Sun
#define VXO_neptune (5470)
// Neptune's orbital inclination
#define OI_neptune (0.112)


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
valarray<double> rhs(double t, const valarray<double> yvec, System& sys);
valarray<double> rhs2Body(double t, const valarray<double> yvec, System& sys);
valarray<double> rhsNBody(double t, const valarray<double> yvec, System& sys);
valarray<double> RungeKutta4(double t0, valarray<double> y0, double h, double tf);

#endif
