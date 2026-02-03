#ifndef HAMILTONIAN_H
#define HAMILTONIAN_H

#include "waveFunction.h"

class Hamiltonian {
public:
    double potential(double x) const {
        return x*x*x*x - 2.5*x*x;
    }

    double local_energy(double x, const WaveFunction& psi) const {
        double kin = -0.5 * psi.laplacian(x) / psi.eval(x);
        return kin + potential(x);
    }
};

#endif
