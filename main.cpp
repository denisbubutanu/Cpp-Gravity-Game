#include "Planet.hpp"
#include "definitions.hpp"
#include "System.hpp"
#include "rk4.hpp"
#include "2body.hpp"
#include "leapfrog.hpp"
#include <list>
#include <iostream>
#include <valarray>


Planet mercury("Mercury", M_mercury, R_mercury, OR_mercury, {0, OR_mercury * cos(OI_mercury), OR_mercury * sin(OI_mercury)}, {VXO_mercury, 0, 0});
Planet venus("Venus", M_venus, R_venus, OR_venus, {0, OR_venus * cos(OI_venus), OR_venus * sin(OI_venus)}, {VXO_venus, 0, 0});
Planet earth("Earth", M_earth, R_earth, OR_earth, {0, OR_earth * cos(OI_earth), OR_earth * sin(OI_earth)}, {VXO_earth, 0, 0});
Planet mars("Mars", M_mars, R_mars, OR_mars, {0, OR_mars * cos(OI_mars), OR_mars * sin(OI_mars)}, {VXO_mars, 0, 0});
Planet jupiter("Jupiter", M_jupiter, R_jupiter, OR_jupiter, {0, OR_jupiter * cos(OI_jupiter), OR_jupiter * sin(OI_jupiter)}, {VXO_jupiter, 0, 0});
Planet saturn("Saturn", M_saturn, R_saturn, OR_saturn, {0, OR_saturn * cos(OI_saturn), OR_saturn * sin(OI_saturn)}, {VXO_saturn, 0, 0});
Planet uranus("Uranus", M_uranus, R_uranus, OR_uranus, {0, OR_uranus * cos(OI_uranus), OR_uranus * sin(OI_uranus)}, {VXO_uranus, 0, 0});
Planet neptune("Neptune", M_neptune, R_neptune, OR_neptune, {0, OR_neptune * cos(OI_neptune), OR_neptune * sin(OI_neptune)}, {VXO_neptune, 0, 0});

//Note, the z coords were found out by 

int main() {
    /*
    earth.printInfo();
    const std::valarray<double> point = {0.1, 1.7, 2.4};
    std::cout << "Distance to point: " << earth.distance_to_point(point) << "\n";
    print_valarray(earth.gravity_at_point(point));

    list<Planet> sys_planetlist = {mercury, venus, earth, mars, jupiter, saturn, uranus, neptune};
    System sys("Solar System", "Sun", M_sun, R_sun, T_sun, 1, {0, 0, 0}, {10, 12, 14}, sys_planetlist);
    sys.printInfo();
    print_valarray(sys.get_barycenter_position());
    print_valarray(sys.get_barycenter_velocity());
    print_valarray(sys.gravity_at_point({15.4, 65.42, 12.21}));
    */
     std::valarray<double> state = {0.0 /* x_s */ , 0.0 /* y_s */, 0.0 /* z_s */, 
                        0.0 /* vx_s */, 0.0 /* vy_s */, 0.0 /* vz_s */, 
                        0.0 /* x_p */, OR_earth * cos(OI_earth) /* y_p */, OR_earth * sin(OI_earth) /* z_p */,
                           VXO_earth /* vx_p */, 0.0 /* vy_p */, 0.0 /* vz_p */};

    
    double t = 0.0;
    double h = 10000;
    int N = 10000;

    for (int i = 0; i < N; ++i) {
        std::cout << (state[6] / OR_earth) << " " << (state[7] / OR_earth) << " " << (state[8] / OR_earth) << "\n";
        //state = RungeKutta4(t, state, h, t + h, rhs_2Body);
        state = Leapfrog(t, state, h, t+h, rhs_2Body);
        t += h;
    }

    return 0;
}