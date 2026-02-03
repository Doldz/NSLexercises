#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include "random.h"

using namespace std;

Random rnd;


float error(float av,float av2,int n){ //funzione che calcola lo scarto quadratico medio
   if(n <= 0){
       return 0; //escludiamo il caso del primo blocco perchè non ha senso applicare la formula classica
   }else{
       return sqrt((av2-pow(av,2))/n);
   }
}

// funzione che fa il passo del random walk casuale lungo un asse casuale
void rnd_walk_latt(double (&pos)[3]){
   if(rnd.Rannyu()>0.5){
      pos[int(rnd.Rannyu(0,3))] += 1;
   }else{
      pos[int(rnd.Rannyu(0,3))] += -1;
   }
}


//funzione che fa il passo del random walk casuale lungo una direzione casuale
void rnd_walk_cont(double (&pos)[3]){
   double theta = acos(1-2*rnd.Rannyu());
   double phy = rnd.Rannyu(0,2*M_PI);

   pos[0] += cos(phy)*sin(theta);
   pos[1] += sin(phy)*sin(theta);
   pos[2] += cos(theta);
}

double norma2(double *vec){
   
   double x = vec[0];
   double y = vec[1];
   double z = vec[2];
   return (x*x+y*y+z*z);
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

   ofstream data("data_lattice.out");
   ofstream data1("data_continuum.out");

   
   const int N_blocks = 100;  //numero di blocchi
   const int L = 100;         // camminatori per blocco
   // const int M = N_blocks* L; //numero di lanci 10000
   const int steps = 100;     //numero di passi per il RW

   double pos_latt[N_blocks*L][3]={0};
   double pos_cont[N_blocks*L][3]={0};
  
   for(int i = 0; i < steps ; i++){ // ciclo sui passi

      double sum_prog_latt = 0;
      double sum2_prog_latt = 0;
      double sum_prog_cont = 0;
      double sum2_prog_cont = 0;

      for(int k = 0; k < N_blocks ; k++){ // ciclo sui blocco
      
         double sum_latt = 0;
         double sum_cont = 0;

         for(int j = 0 ; j < L ; j++){ //ciclo nei blocchi

            //aggirono le poszioni dei due RW
            rnd_walk_latt(pos_latt[k*L+j]);
            rnd_walk_cont(pos_cont[k*L+j]);

            //aggiorniamo i vettori delle medie
            sum_latt += norma2(pos_latt[k*L+j]);
            sum_cont += norma2(pos_cont[k*L+j]);
         }

         sum_prog_latt += sqrt(sum_latt/L); //faccio la somma progressiva delle medie delle medie
         sum2_prog_latt+= sum_latt/L; // faccio la somma progressima dei quadrati delle medie
         sum_prog_cont += sqrt(sum_cont/L);
         sum2_prog_cont += sum_cont/L; 
      }

      double mean_latt = sum_prog_latt/ N_blocks;
      double mean2_latt = sum2_prog_latt / N_blocks;

      double err_latt = error(mean_latt, mean2_latt, N_blocks-1);

      data << i+1 << " " << mean_latt << " " << err_latt << endl;

      double mean_cont = sum_prog_cont/ N_blocks;
      double mean2_cont = sum2_prog_cont / N_blocks;

      double err_cont = error(mean_cont, mean2_cont, N_blocks-1);

      data1 << i+1 << " " << mean_cont << " " << err_cont << endl;


   }

   

   data.close();  
   data1.close();  
   rnd.SaveSeed();
   return 0;
}