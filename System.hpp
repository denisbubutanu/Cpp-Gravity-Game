#ifndef SYSTEM_HPP
#define SYSTEM_HPP


#include <iostream>
#include <valarray>
#include <cmath>
#include <string>
#include <list>
#include "Planet.hpp"
#include "definitions.hpp"
#include <list>
using namespace std;


class System {
    public:
        string name;
        string star_name;
        double star_mass;
        double star_radius;
        double star_temp;
        double star_luminosity;
        valarray<double> star_X;
        valarray<double> star_V;
        list<Planet> planetList;


        System(string S_n, string s_n, double s_m, double s_r, double s_t, double s_l, valarray<double> pos, valarray<double> vel, list<Planet> p_l = {}) : name(S_n), star_name(s_n), star_mass(s_m), star_radius(s_r), star_temp(s_t), star_luminosity(s_l), star_X(pos), star_V(vel), planetList(p_l) {}

        void printInfo();
        valarray<double> get_barycenter_position();
        valarray<double> get_barycenter_velocity();
        valarray<double> gravity_at_point(valarray<double> x);
};

#endif