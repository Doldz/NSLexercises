#ifndef __functions__
#define __functions__

#include <cmath>

class function {

  public:

  virtual double eval (double) const=0;
  virtual ~function() {;};

};


class hamiltonian: public function{
    public:

    hamiltonian(double mu,double sigma){
        m_mu = mu;
        m_sigma = sigma;
        a2 = sigma*sigma;
        a4 = a2*a2;
        inv_a2 = 1./a2;
    };
    ~hamiltonian(){};

    double eval(double x) const override{
        double x_minus_mu = x - m_mu;
        double x_plus_mu  = x + m_mu;
        double exp1 = exp(-(x_minus_mu * x_minus_mu) / (2.0 * a2));
        double exp2 = exp(-(x_plus_mu  * x_plus_mu ) / (2.0 * a2));
        double term1 = ((x_minus_mu * x_minus_mu) / (a4) - inv_a2) * exp1;
        double term2 = ((x_plus_mu  * x_plus_mu ) / (a4) - inv_a2) * exp2;
        double d2f = term1 + term2;
        return pow(x,4)-pow(x,2)*2.5-0.5*d2f/(exp1+exp2);
    };

    void set_mu_sigma(double mu,double sigma){
        m_mu = mu;
        m_sigma = sigma;
        a2 = sigma*sigma;
        a4 = a2*a2;
        inv_a2 = 1./a2;
    };

    private:
    double m_mu,m_sigma,a2,a4,inv_a2;

};

class psi2: public function{
    public:

    psi2(double mu,double sigma){
        m_mu=mu;
        m_sigma=sigma;
    };
    ~psi2(){};

    double eval(double x) const override{
        return pow(exp(-(x-m_mu)*(x-m_mu)/(2*m_sigma*m_sigma))+exp(-(x+m_mu)*(x+m_mu)/(2*m_sigma*m_sigma)),2);
    };

    void set_mu_sigma(double mu,double sigma){
        m_mu=mu;
        m_sigma=sigma;
    };

    private:
    double m_mu,m_sigma;

};

#endif