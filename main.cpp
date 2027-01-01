#include "Planet.hpp"
#include "definitions.hpp"
#include "System.hpp"
#include "rk4.hpp"
#include "Nbody.hpp"
#include "leapfrog.hpp"
#include <list>
#include <iostream>
#include <valarray>
#include <cmath>
#include <variant>
#include <fstream>
#include <vector>


int main() {
    /*
    Note, the z and y coords were found out by finding the y and z coordinates by using the angle at 
    which the planet is angled relative to the Sun's equator
    */
    Planet mercury("Mercury", M_mercury, R_mercury, OR_mercury, {0, OR_mercury * cos(OI_mercury), OR_mercury * sin(OI_mercury)}, {VXO_mercury, 0, 0});
    Planet venus("Venus", M_venus, R_venus, OR_venus, {0, OR_venus * cos(OI_venus), OR_venus * sin(OI_venus)}, {VXO_venus, 0, 0});
    Planet earth("Earth", M_earth, R_earth, OR_earth, {0, OR_earth * cos(OI_earth), OR_earth * sin(OI_earth)}, {VXO_earth, 0, 0});
    Planet mars("Mars", M_mars, R_mars, OR_mars, {0, OR_mars * cos(OI_mars), OR_mars * sin(OI_mars)}, {VXO_mars, 0, 0});
    Planet jupiter("Jupiter", M_jupiter, R_jupiter, OR_jupiter, {0, OR_jupiter * cos(OI_jupiter), OR_jupiter * sin(OI_jupiter)}, {VXO_jupiter, 0, 0});
    Planet saturn("Saturn", M_saturn, R_saturn, OR_saturn, {0, OR_saturn * cos(OI_saturn), OR_saturn * sin(OI_saturn)}, {VXO_saturn, 0, 0});
    Planet uranus("Uranus", M_uranus, R_uranus, OR_uranus, {0, OR_uranus * cos(OI_uranus), OR_uranus * sin(OI_uranus)}, {VXO_uranus, 0, 0});
    Planet neptune("Neptune", M_neptune, R_neptune, OR_neptune, {0, OR_neptune * cos(OI_neptune), OR_neptune * sin(OI_neptune)}, {VXO_neptune, 0, 0});

    list<Planet> sys_planetlist = {mercury, venus, earth, mars, jupiter, saturn, uranus, neptune};
    System sys("Solar System", "Sun", M_sun, R_sun, T_sun, L_sun, {0, 0, 0}, {0, 0, 0}, sys_planetlist);
    valarray centre_drift = sys.get_barycenter_velocity();
    System& sys_ref = sys;

    //std::valarray<double> state = {0.0 /* x_s */ , 0.0 /* y_s */, 0.0 /* z_s */, 
    //                            0.0 /* vx_s */, 0.0 /* vy_s */, 0.0 /* vz_s */, 
    //                            0.0 /* x_p */, OR_earth * cos(OI_earth) /* y_p */, OR_earth * sin(OI_earth) /* z_p */,
    //                            VXO_earth /* vx_p */, 0.0 /* vy_p */, 0.0 /* vz_p */};

    

    double t = 0.0;
    double h = 43200;
    int N = 123000;

    std::valarray<double> state((sys.planetList.size() + 1) * 6);
    sys.star_V -= centre_drift;
    state[0] = sys.star_X[0];
    state[1] = sys.star_X[1];
    state[2] = sys.star_X[2];
    state[3] = sys.star_V[0];
    state[4] = sys.star_V[1];
    state[5] = sys.star_V[2];
    std::size_t i = 6;
    for (Planet& planet : sys.planetList) {
        planet.V -= centre_drift;
        state[i] = planet.X[0];
        state[i + 1] = planet.X[1];
        state[i + 2] = planet.X[2];
        state[i + 3] = planet.V[0];
        state[i + 4] = planet.V[1];
        state[i + 5] = planet.V[2];
        i += 6;
    }



    /* The code snippet below is what I used to show how rk4 deforms and eventually EJECTS earth from the Sun's orbit. 
    It is around 158 orbits and 19 steps. Obviously as the spiral gets closer to Earth, rk4 fits in more orbits as Earth loses energy.
    Eventually it gets too close to the Sun as it is losing energy, where eventually the gravitational forces increase and the Earth is flung out.
    double h = 1658000; 
    int N = 3000;

    for (int i = 0; i < N; ++i) {
        std::cout << (state[18] - state[0]) / OR_earth << " "<< (state[19] - state[1]) / OR_earth << " "<< (state[20] - state[2]) / OR_earth << "\n";
        state = RungeKutta4(t, state, h, t + h, rhs_NBody, sys_ref);
        //state = Leapfrog(t, state, h, t+h, rhs_NBody, sys_ref);
        t += h;
    }
return 0;
}
*/




    std::vector<std::ofstream> datFiles;
    for (Planet& planet : sys.planetList) {
        datFiles.emplace_back("leapfrog3d" + planet.name + ".dat");
    }
    for (int i = 0; i < N; ++i) {
        if (i % 10 == 0) {
            std::size_t id = 6;
            for (std::ofstream& file : datFiles) {
                file << (state[id] - state[0]) / OR_earth << " " << (state[id + 1] - state[1]) / OR_earth << " " << (state[id + 2] - state[2]) / OR_earth << "\n";
                id += 6; 
            }
        }
        //state = RungeKutta4(t, state, h, t + h, rhs_NBody, sys_ref);
        state = Leapfrog(t, state, h, t + h, rhs_NBody, sys_ref);
        t += h;
    }
    return 0;
}