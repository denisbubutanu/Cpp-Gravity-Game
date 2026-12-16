#include <iostream>
#include <valarray>
#include <cmath>
#include <string>
#include <list>
#include "Planet.hpp"
#include "definitions.hpp"
#include "System.hpp"
using namespace std;


void System::printInfo() {
    cout << "System name: " << name
        <<"\nStar Name: " << star_name
        << "\nStar mass: " << star_mass
        << "\nStar radius: " << star_radius 
        << "\nStar temperature: " << star_temp
        << "\nStar luminosity: " << star_luminosity  
        << "\nStar coordinates: (";
        for (int i = 0; i < star_X.size(); i++) {
            cout << star_X[i];
            if (i < star_X.size() - 1) {
                cout << ", ";
            } else {
                cout << ")";
            }
            }
        cout << "\nStar velocity components: (";
        for (int i = 0; i < star_V.size(); i++) {
            cout << star_V[i];
            if (i < star_V.size() - 1) {
                cout << ", ";
            } else {
                cout << ")";
            }
        }
        if (planetList.size() == 0) {
            cout << "\nStar planets = ()" << endl;
        } else {
        cout << "\nStar planets: (";
        for (Planet planet : planetList) {
            cout << planet.name;
            if (planet.name == planetList.back().name) {
                cout << ")";
            } else {
                cout << ", ";
            }
        }
        cout << endl; 
        }
    }


valarray<double> System::get_barycenter_position() {
    if (planetList.size() == 0) {
        return star_X;
    } else {
        valarray<double> numerator(0.0, planetList.front().X.size());
        numerator += star_mass * star_X;
        double denominator = star_mass;
        for (Planet planet : planetList) {
            numerator += (planet.mass * planet.X);
            denominator += planet.mass;
    }
    valarray<double> X_COM = numerator / denominator;
    return X_COM;
    }
}


valarray<double> System::get_barycenter_velocity() {
    if (planetList.size() == 0) {
        return star_V;
    } else {
        valarray<double> numerator(0.0, planetList.front().V.size());
        numerator += star_mass * star_V;
        double denominator = star_mass;
        for (Planet planet : planetList) {
            numerator += (planet.mass * planet.V);
            denominator += planet.mass;
    }
    valarray<double> V_COM = numerator / denominator;
    return V_COM;
    }
}

valarray<double> System::gravity_at_point(valarray<double> x) {
    valarray<double> system_grav_at_x(0.0, star_X.size());
    valarray<double> difference = star_X - x;
    double r = sqrt((difference * difference).sum());
    system_grav_at_x += (G_SI * star_mass)/(r * r * r) * difference; 
    for (Planet planet : planetList) {
        valarray<double> difference = planet.X - x;
        double r = sqrt((difference * difference).sum()); 
        system_grav_at_x += (G_SI * planet.mass)/(r * r * r) * difference;
    }
    return system_grav_at_x;
}