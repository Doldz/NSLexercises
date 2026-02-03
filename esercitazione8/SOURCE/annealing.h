#ifndef __annealing__
#define __annealing__

#include "metropolis.h"
#include "functions.h"

using namespace std;

class annealing {
    public:

    annealing(Random *rand,double mu_i,double sigma_i,int n_blocks,int n_steps){
        m_Rand = rand;
        m_mu = mu_i;
        m_sigma = sigma_i;
        mustep = m_mu * 0.1; //primo salto sarà del 10% poi ad ogni ciclo aggiorneremo il valore per avere una accuratezza del 50 %
        sigmastep = m_sigma * 0.1;
        m_n_blocks = n_blocks;
        m_n_steps = n_steps;
    };
    ~annealing(){};

    void optimize();

    private:

    Random* m_Rand;

    double T = 1.0;
    double T_f = 10e-4;

    int n_max = 30; //numero massimo di operazioni per blocco

    int attempted,accepted,blockcounter;
    int m_n_blocks,m_n_steps;
    double beta,extraction;
    double mustep,sigmastep;
    double oldintvalue,newintvalue;
    double newmu,newsigma,m_mu,m_sigma;

};


#endif