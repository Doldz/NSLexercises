#include "metropolis.h"
#include <iostream>
#include <fstream>
#include <vector>
#include <cmath>

using namespace std;

double integral::blckIntegrate(int n_blck, int n_steps,function& f, function& dist ){
    double media = 0;
    for(int i = 0; i < n_blck;i++ ){
        media += integrate(n_steps, f, dist)/n_blck;
    }
    return media;
}

double integral::blckIntegrate(int n_blck, int n_steps,function& f, function& dist, double& err ){
    double sum = 0;
    double sum2 = 0;
    double integ;
    for(int i = 0; i < n_blck;i++ ){
        integ = integrate(n_steps,  f, dist);
        sum += integ/n_blck;
        sum2 += integ*integ/n_blck;
    }

    err = sqrt((sum2-pow(sum,2))/n_blck);
    return sum;
}

double integral::integrate(int npoints, function& f, function& dist,ofstream& sampling){
    reset();
    intMedia = 0;
    double x = 0;
    for(int i = 0; i < npoints; i++){
        x = move(x,dist);
        sampling <<  x << endl;
        intMedia += f.eval(x)/(double)npoints;
    }

    m_usedstep = m_step;
    m_step*=(1+1.9*(get_acceptancerate()-0.5));

    return intMedia;
}


double integral::integrate(int npoints, function& f, function& dist){
    reset();
    intMedia = 0;
    double x = 0;
    for(int i = 0; i < npoints; i++){
        x = move(x,dist);
        intMedia += f.eval(x)/(double)npoints;
    }

    m_usedstep = m_step;
    m_step*=(1+1.9*(get_acceptancerate()-0.5));

    return intMedia;
}

double integral::move(double x, const function& dist){
    attempted++;
    stepAttempt =  x + (m_Rand->Rannyu()-0.5)*2*m_step;
    if(m_Rand->Rannyu() < dist.eval(stepAttempt)/dist.eval(x)){

        accepted++;
        return stepAttempt;
    }

    return x;
}

void integral::reset(){
    accepted = 0;
    attempted = 0;
}

const double integral::get_acceptancerate(){
    return accepted/(double)attempted;
}

void integral::set_step(double step){
    m_step = step;
}