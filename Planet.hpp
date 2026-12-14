#ifndef PLANET_H_
#define PLANET_H_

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

        void printInfo() {
            cout << "Planet name: " << name
                << "\nPlanet mass: " << mass
                << "\nPlanet radius: " << radius
                << "\nPlanet orbital radius: " << orbital_radius
                << "\nPlanet coordinates: (";
                for (int i = 0; i < X.size(); i++) {
                    cout << X[i];
                    if (i < X.size() - 1) {
                        cout << ", ";
                    } else {
                        cout << ")";
                    }
                }
                cout << "\nPlanet velocity components: (";
                for (int i = 0; i < V.size(); i++) {
                    cout << V[i];
                    if (i < V.size() - 1) {
                        cout << ", ";
                    } else {
                        cout << ")";
                    }
                }
                cout << endl; 
            }

        double distance_to_point(valarray<double> x) {
            valarray<double> difference = X - x;
            double r = sqrt((difference * difference).sum());
            return r;
        }

        valarray<double> gravity_at_point(valarray<double> x) {
            valarray<double> grav_at_x(x.size());
            double r = distance_to_point(x);
            for (int i = 0; i < grav_at_x.size(); i++) {
                grav_at_x[i] = ((G_SI * mass) / (r*r*r)) * (X[i] - x[i]);
            }
                return grav_at_x;
            }
        };


Planet mercury("Mercury", M_mercury, R_mercury, OR_mercury, {1, 1}, {3, 6});
Planet venus("Venus", M_venus, R_venus, OR_venus, {2, 2}, {3, 6});
Planet earth("Earth", M_earth, R_earth, OR_earth, {3, 3}, {3, 6});
Planet mars("Mars", M_mars, R_mars, OR_mars, {4, 4}, {3, 6});
Planet jupiter("Jupiter", M_jupiter, R_jupiter, OR_jupiter, {5, 5}, {3, 6});
Planet saturn("Saturn", M_saturn, R_saturn, OR_saturn, {6, 6}, {3, 6});
Planet uranus("Uranus", M_uranus, R_uranus, OR_uranus, {7, 7}, {3, 6});
Planet neptune("Neptune", M_neptune, R_neptune, OR_neptune, {1, 1}, {3, 6});

#endif

