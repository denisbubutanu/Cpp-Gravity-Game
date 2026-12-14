#include <iostream>
#include <cmath>

#include "root_finder.hpp"

using namespace std;

int bisection(double &xi,  // output : store root value here
              double a0,   // input  : low end of initial interval
              double b0,   // input  : high end of initial interval
              double TOL   // input  : error tolerance
) {

    /* Initiating the algorithm */
    double a, b, c, fa, fb, fc;
    int i;

    a=a0;
    b=b0;

    fa = f(a);
    fb = f(b);

    cout << "Initial interval [a0,b0] = [" << a << "," << b << "]\n";
    cout << "f(a0) = " << fa << endl;
    cout << "f(b0) = " << fb << endl;

    /* Check that initial interval brackets the root */
    if (fa*fb>=0) {
        cout << "ERROR: Input does not satisfy condition f(a0)f(b0)<0.\nExiting..." << endl;
        return 1;
    }

    i=0;

    /* The main iteration loop */
    while ((fabs(b-a) > TOL)) {
        c = 0.5*(a+b);
        fc = f(c);

        /* uncomment next line to print out data on each iteration */
        // cout << i << ' ' << a << ' ' << b << ' ' << fc << endl;
        // printf("%ld %.10lf %.10lf %.10lf\n", i, a, b, fc);

        /* If we stumble upon the root exit the loop */
        if (fc == 0) {
            break;
        }

        if (fa*fc > 0) {
          a = c;
          fa = fc;
        } else {
          b = c;
          fb = fc;
        }
        i++;
    }

    xi = c; // <-- no need to dereference xi (not a pointer)

    cout << "Bisection finished after " << i << " iterations." << endl;

    return 0;
}
