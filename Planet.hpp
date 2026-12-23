#ifndef PLANET_HPP
#define PLANET_HPP

#include "definitions.hpp"
#include <iostream>
#include <valarray>
#include <cmath>
#include <string>
using namespace std;

class Planet {
    public:
        string name;
        double mass;
        double radius;
        double orbital_radius;
        valarray<double> X;
        valarray<double> V;


        Planet(string n, double m, double r, double o_r, valarray<double> pos, valarray<double> vel) : name(n), mass(m), radius(r), orbital_radius(o_r), X(pos), V(vel) {}

        void printInfo();
        double distance_to_point(valarray<double> x);
        valarray<double> gravity_at_point(valarray<double> x);

};

#endif

