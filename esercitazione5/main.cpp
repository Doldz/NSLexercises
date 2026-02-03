#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <iomanip>
#include "random.h"

using namespace std;

Random rnd;
const double a_0 = 1;


int sgn(double x ){
   if(x >= 0){
      return 1;
   }else{
      return -1;
   }
}


float error(float av,float av2,int n){ //funzione che calcola lo scarto quadratico medio
   if(n <= 0){
       return 0; //escludiamo il caso del primo blocco perchè non ha senso applicare la formula classica
   }else{
       return sqrt((av2-pow(av,2))/n);
   }
}

//campmionamento metropolis hastings in 3D per le autofunzioni
int metro_uniform(double (*distrib)(double [3]), double (&pos)[3],double radius){

   double x = pos[0];
   double y = pos[1];
   double z = pos[2];

   //genero un nuovo punto con un distribuzione uniforme attorno al punto precedente
   double new_x = rnd.Rannyu(x - radius,x + radius);
   double new_y = rnd.Rannyu(y - radius,y + radius);
   double new_z = rnd.Rannyu(z - radius,z + radius);

   double new_pos[] = {new_x,new_y,new_z};


   double acc_prob = distrib(new_pos)/distrib(pos);

   
   if(acc_prob > rnd.Rannyu()){
      pos[0] = new_pos[0];
      pos[1] = new_pos[1];
      pos[2] = new_pos[2];
      return 1;
   }  

   return 0;
}

int metro_normal(double (*distrib)(double [3]), double (&pos)[3],double radius){
   double x = pos[0];
   double y = pos[1];
   double z = pos[2];

   //genero un nuovo punto con un distribuzione uniforme attorno al punto precedente
   double new_x = rnd.Gauss(x,radius);
   double new_y = rnd.Gauss(y,radius);
   double new_z = rnd.Gauss(z,radius);

   double new_pos[] = {new_x,new_y,new_z};


   double acc_prob = distrib(new_pos)/distrib(pos);

   if(acc_prob > rnd.Rannyu()){
      pos[0] = new_pos[0];
      pos[1] = new_pos[1];
      pos[2] = new_pos[2];
      return 1;
   }  
   return 0;
}

//autofunzioni


double phy100_2(double *pos){
   double x = pos[0];
   double y = pos[1];
   double z = pos[2];

   double r = sqrt(x*x+y*y+z*z);

   return pow(pow(a_0,-3/2)/sqrt(M_PI)*exp(-r/a_0),2);
}


double phy210_2(double *pos){
   double x = pos[0];
   double y = pos[1];
   double z = pos[2];

   double r = sqrt(x*x+y*y+z*z);

   return pow((pow(a_0, -2.5) / 8.0) * sqrt(2.0 / M_PI) * r * exp(-r / (2.0 * a_0)) * (z / r), 2);
}

//calcolo la distanza dall'origine ovvero il raggio dell'orbitale

double norma(double *pos){
   double x = pos[0];
   double y = pos[1];
   double z = pos[2];

   return sqrt(x*x+y*y+z*z);
   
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

   
   const int M = 1e5;  //numero di iteazioni
   const int N = 100;   //numero di blocchi per il data blocking
   const int L = int(M/N); //lunghezza dei blocchi


   string distrib[] = {"uniform", "normal"};
   string function[] = {"phy100","phy210"};

   for(int d = 0; d < int(sizeof(distrib)/sizeof(distrib[0])); d++ ){


      double pos[]={3*a_0,3*a_0,3*a_0};
      double pos1[]={9*a_0,9*a_0,9*a_0};

      double sum_prog = 0 ;
      double sum2_prog = 0;
      double sum1_prog = 0 ;
      double sum12_prog = 0;

      string doc_title = distrib[d] + "_" + function[0];
      string raw_title = distrib[d] + "_" + function[0] + "_raw";
      ofstream data(doc_title);
      ofstream raw(raw_title);

      string doc_title_1 = distrib[d] +"_" + function[1];
      string raw_title_1 = distrib[d] + "_" + function[1] + "_raw";
      ofstream data1(doc_title_1);
      ofstream raw1(raw_title_1);

      //variabili di supporto per ottenere il valore di accettazione in fase di scelta del passo
      double passo = a_0;
      double passo1 = a_0;

      for(int i=0; i<=N; i++){

         double sum = 0 ;
         double sum1 = 0;
         
         int accepted = 0;
         int accepted1 = 0;
         
         for(int j = 0; j <=L; j ++){

            //se sto facendo delle simulazioni con distribuzione uniforme
            if(d==0){
               accepted += metro_uniform(phy100_2,pos,passo);
               accepted1 += metro_uniform(phy210_2,pos1,2*passo1);

            }else{
               accepted += metro_normal(phy100_2,pos,passo);
               accepted1 += metro_normal(phy210_2,pos1,2*passo1);
            }
            

            raw << pos[0] << " " << pos[1] << " " << pos[2] << endl;
            raw1 << pos1[0] << " " << pos1[1] << " " << pos1[2] << endl;


            sum += norma(pos);
            sum1 += norma(pos1);         
            
         }

         //aggiorno la lunghezza del passo per tenere l'accettanza al 50%
         passo*=(1+1.9*(accepted/(double)L-0.5));
         passo1*=(1+1.9*(accepted1/(double)L-0.5));

         sum_prog += sum/L;
         sum2_prog += pow(sum/L,2);

         sum1_prog += sum1/L;
         sum12_prog += pow(sum1/L,2);


         double err = error(sum_prog/(i+1),sum2_prog/(i+1),i);

         double err1 = error(sum1_prog/(i+1),sum12_prog/(i+1),i);


         data << i << setw(12) << sum_prog/(i+1) << setw(12) << err << setw(12) << accepted/(double)L << endl;
         data1 << i <<  setw(12) << sum1_prog/(i+1) <<  setw(12) << err1  << setw(12) << accepted1/(double)L << endl;
         

      }

      raw.close();
      data.close(); 
      raw1.close();
      data1.close();
   }

   
    
   rnd.SaveSeed();
   return 0;
}