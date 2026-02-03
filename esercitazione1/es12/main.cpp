#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "random.h"

using namespace std;
 
int main (int argc, char *argv[]){

   Random rnd;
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


   // creo un programma che genera 3 file in cui sono contenute in sequenza le 10^4
   // realizzazioni di S_N per i vari set di N e per le varie distribuzioni di probabilità
   string distrib[] = {"standard", "exponential", "cauchy"};
   const int N[] = {1,2,10,100};
   const int M = 10000;





   for(int d = 0; d < int(sizeof(distrib)/sizeof(distrib[0])); d++ ){

      for(int i = 0; i <  int(sizeof(N) / sizeof(N[0])); i++){

         
         string doc_title = distrib[d]+ to_string(N[i]);
         ofstream data(doc_title);


            for(int j = 0; j <= M; j++){

               double S_N = 0;
               for(int k = 0; k < N[i]; k++){
                  if(d == 0){
                     S_N += rnd.Rannyu();
                  }else if(d == 1){
                     S_N += rnd.Exponential(1);
                  }else{
                     S_N += rnd.CauchyLorentz(0,1);
                  }
               }
            
            S_N = S_N/N[i];
            data << S_N << endl;
         }

         data.close();

      }

   }

   rnd.SaveSeed();
   return 0;
}