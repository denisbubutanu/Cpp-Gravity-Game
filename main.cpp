#include "Planet.hpp"
#include "definitions.hpp"

#include <iostream>
#include <valarray>


Planet mercury("Mercury", M_mercury, R_mercury, OR_mercury, {1, 1, 1}, {3, 6, 1});
Planet venus("Venus", M_venus, R_venus, OR_venus, {2, 2, 2}, {3, 6, 1});
Planet earth("Earth", M_earth, R_earth, OR_earth, {3, 3, 3}, {3, 6, 1});
Planet mars("Mars", M_mars, R_mars, OR_mars, {4, 4, 4}, {3, 6, 1});
Planet jupiter("Jupiter", M_jupiter, R_jupiter, OR_jupiter, {5, 5, 5}, {3, 6, 1});
Planet saturn("Saturn", M_saturn, R_saturn, OR_saturn, {6, 6, 6}, {3, 6, 1});
Planet uranus("Uranus", M_uranus, R_uranus, OR_uranus, {7, 7, 7}, {3, 6, 1});
Planet neptune("Neptune", M_neptune, R_neptune, OR_neptune, {8, 8, 8}, {3, 6, 1});


void print_valarray(const std::valarray<double>& v) {
    std::cout << "(";
    for (size_t i = 0; i < v.size(); ++i) {
        std::cout << v[i];
        if (i + 1 < v.size()) {
            std::cout << ", ";
        }
    }
    std::cout << ")\n";
}

int main() {
    Planet earth("Earth", M_earth, R_earth, OR_earth, {3.0, 3.0, 3.0}, {3.0, 6.0, 1.0});
    earth.printInfo();
    const std::valarray<double> point = {0.1, 1.7}; // Match 2D coordinates of earth
    std::cout << "Distance to point: " << earth.distance_to_point(point) << "\n";
    print_valarray(earth.gravity_at_point(point));

    return 0;
}


