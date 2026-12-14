#include <iostream>
#include <valarray>
#include <cmath>
#include <string>
#include <list>
#include "Planet.hpp"
#include "definitions.hpp"
using namespace std;


void print_valarray(const valarray<double>& v) {
    cout << "(";
    for (size_t i = 0; i < v.size(); ++i) {
        cout << v[i];
        if (i + 1 < v.size()) cout << ", ";
    }
    cout << ")\n";
};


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

        void printInfo() {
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


        valarray<double> get_barycenter_position() {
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


        valarray<double> get_barycenter_velocity() {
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

        valarray<double> gravity_at_point(valarray<double> x) {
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
    };




int main() {

    list<Planet> planets = {earth};

    System sys("Solar System", "Sun", M_sun, R_sun, T_sun, 3000, {10.0, 20.0, 11.4}, {3.6, 4.0, 6.7}, planets);
    sys.printInfo();
    print_valarray(sys.get_barycenter_position());
    print_valarray(sys.get_barycenter_velocity());
    print_valarray(sys.gravity_at_point({15.4, 65.42, 12.21}));
    return 0;
}