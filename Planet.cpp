#include "Planet.hpp"
#include <iostream>
#include <cmath>

using namespace std;

void print_valarray(const valarray<double>& v) {
    cout << "(";
    for (size_t i = 0; i < v.size(); ++i) {
        cout << v[i];
        if (i + 1 < v.size()) cout << ", ";
    }
    cout << ")\n";
}

void Planet::printInfo() {
    cout << "Planet name: " << name
         << "\nPlanet mass: " << mass
         << "\nPlanet radius: " << radius
         << "\nPlanet coordinates: (";
    for (size_t i = 0; i < X.size(); ++i) {
        cout << X[i];
        if (i + 1 < X.size()) {
            cout << ", ";
        } else {
            cout << ")";
        }
    }
    cout << "\nPlanet velocity components: (";
    for (size_t i = 0; i < V.size(); ++i) {
        cout << V[i];
        if (i + 1 < V.size()) {
            cout << ", ";
        } else {
            cout << ")";
        }
    }
    cout << endl;
}

double Planet::distance_to_point(valarray<double> x) {
    valarray<double> difference = X - x;
    double r = sqrt((difference * difference).sum());
    cout << "distance to point is " << r << endl;
    return r;
}

valarray<double> Planet::gravity_at_point(valarray<double> x) {
    valarray<double> grav_at_x(x.size());
    double r = distance_to_point(x);
    for (size_t i = 0; i < grav_at_x.size(); ++i) {
        grav_at_x[i] = ((G_SI * mass) / (r * r * r)) * (X[i] - x[i]);
    }
    return grav_at_x;
}