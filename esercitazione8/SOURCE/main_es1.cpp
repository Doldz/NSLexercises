#include <iostream>
#include <iomanip>
#include <fstream>
#include <string>
#include <cmath>
#include "random.h"
#include "functions.h"
#include "metropolis.h"

using namespace std;

Random rnd;

float error(float av,float av2,int n){ //funzione che calcola lo scarto quadratico medio
   if(n <= 0){
       return 0; //escludiamo il caso del primo blocco perchè non ha senso applicare la formula classica
   }else{
       return sqrt((av2-pow(av,2))/n);
   }
} 


int main (int argc, char *argv[]){

   
   int seed[4];
   int p1, p2;
   ifstream Primes("Primes");
   if (Primes.is_open()){
      Primes >> p1 >> p2 ;
   } else cerr << "PROBLEM: Unable to open Primes" << endl;
   Primes.close();

   ifstream input("seed.in");
   string property;
   if (input.is_open()){
      while ( !input.eof() ){
         input >> property;
         if( property == "RANDOMSEED" ){
            input >> seed[0] >> seed[1] >> seed[2] >> seed[3];
            rnd.SetRandom(seed,p1,p2);
         }
      }
      input.close();
   } else cerr << "PROBLEM: Unable to open seed.in" << endl;

   double step = 4;
   double mu = 1;
   double sigma = 0.5;
   int nsteps = 1000;
   int nblocks=1000;

   
   integral integ(&rnd,step);
   psi2 wavefunction2(mu,sigma);
   hamiltonian psiH(mu,sigma);
  

   double sum_prog = 0;
   double sum2_prog = 0;

   ofstream data("../OUTPUT/integrals.dat");
  
   for(int i=0; i<=nblocks; i++){

      double integral = integ.integrate(nsteps,psiH,wavefunction2);
         
      sum_prog += integral;
      sum2_prog += pow(integral,2);

      double err = error(sum_prog/(i+1),sum2_prog/(i+1),i);

      data << setw(12) << i << setw(12) << (sum_prog/(i+1) )<< setw(12) << err << setw(12) << endl;

   }

   

   data.close();
   
   rnd.SaveSeed();
   return 0;
}