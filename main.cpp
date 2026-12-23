#include "Planet.hpp"
#include "definitions.hpp"
#include "System.hpp"
#include "rk4.hpp"
#include "2body.hpp"
#include "leapfrog.hpp"
#include <list>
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

int main() {
    /*
    Planet earth("Earth", M_earth, R_earth, OR_earth, {3.0, 3.0, 3.0}, {3.0, 6.0, 1.0});
    earth.printInfo();
    const std::valarray<double> point = {0.1, 1.7, 2.4};
    std::cout << "Distance to point: " << earth.distance_to_point(point) << "\n";
    print_valarray(earth.gravity_at_point(point));

    list<Planet> sys_planetlist = {earth};
    System sys("Solar System", "Sun", M_sun, R_sun, T_sun, 1, {0, 0, 0}, {10, 12, 14}, sys_planetlist);
    sys.printInfo();
    print_valarray(sys.get_barycenter_position());
    print_valarray(sys.get_barycenter_velocity());
    print_valarray(sys.gravity_at_point({15.4, 65.42, 12.21}));
    */
   std::valarray<double> state = {0.0, 0.0, 0.0, 0.0, 0.0, Y0_EARTH, VX0_EARTH, 0.0};
   double t = 0.0;
   double h = 10000;
   int N = 10000;

    for (int i = 0; i < N; ++i) {
        std::cout << state[4] << " " << state[5] << "\n";
        state = RungeKutta4(t, state, h, t + h, rhs_2Body);
        t += h;
    }
<<<<<<< HEAD:Gravity Game code/main.cpp

    return 0;
}
    /*
=======
    */
   
>>>>>>> ccff6751fcef2f59637e5d4d1eba0951f0009c41:main.cpp
    std::valarray<double> state = {0.0, 0.0, 0.0, 0.0, 0.0, Y0_EARTH, VX0_EARTH, 0.0};
    double t = 0.0;
    double h = 10000;
    int N = 10000;
    for (int i = 0; i < N; ++i) {
        std::cout << state[4] << " " << state[5] << "\n";
        state = Leapfrog(t, state, h, t+h, rhs_2Body);
        t += h;
    }
<<<<<<< HEAD:Gravity Game code/main.cpp
=======
    
>>>>>>> ccff6751fcef2f59637e5d4d1eba0951f0009c41:main.cpp
    return 0;
}
    */


