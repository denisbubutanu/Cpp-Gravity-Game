#include <iostream>
#include <valarray>
#include <cmath>
#include <string>
#include <list>
#include "definitions.hpp"
#include "Planet.hpp"
using namespace std;


void print_valarray(const valarray<double>& v) {
    cout << "(";
    for (size_t i = 0; i < v.size(); ++i) {
        cout << v[i];
        if (i + 1 < v.size()) cout << ", ";
    }
    cout << ")\n";
};


class Planet {
    public:
        string name;
        double mass;
        double radius;
        valarray<double> X;
        valarray<double> V;


        Planet(string n, double m, double r, valarray<double> pos, valarray<double> vel) : name(n), mass(m), radius(r), X(pos), V(vel) {}

        void printInfo() {
            cout << "Planet name: " << name
                << "\nPlanet mass: " << mass
                << "\nPlanet radius: " << radius 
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
            cout << "distance to point is " << r << endl;
            return r;
        };

        valarray<double> gravity_at_point(valarray<double> x) {
            valarray<double> grav_at_x(x.size());
            double r = distance_to_point(x);
            for (int i = 0; i < grav_at_x.size(); i++) {
                grav_at_x[i] = ((G_SI * mass) / (r*r*r)) * (X[i] - x[i]);
            }
                return grav_at_x;
            };
        };

int main() {
    earth.printInfo();
    print_valarray(earth.gravity_at_point({0.1, 1.7, 2.4}));

    return 0;
};