#ifndef WAVEFUNCTION_H
#define WAVEFUNCTION_H

#include <cmath>

class WaveFunction {
private:
    double mu, sigma;

public:
    WaveFunction(double m, double s) : mu(m), sigma(s) {}

    double eval(double x) const {
        return std::exp(-(x-mu)*(x-mu)/(2*sigma*sigma)) +
               std::exp(-(x+mu)*(x+mu)/(2*sigma*sigma));
    }

    double laplacian(double x) const {
        double s2 = sigma * sigma;

        double g1 = std::exp(-(x-mu)*(x-mu)/(2*s2));
        double g2 = std::exp(-(x+mu)*(x+mu)/(2*s2));

        double d2g1 = ((x-mu)*(x-mu)/s2 - 1.0)/s2 * g1;
        double d2g2 = ((x+mu)*(x+mu)/s2 - 1.0)/s2 * g2;

        return d2g1 + d2g2;
    }
};

#endif
