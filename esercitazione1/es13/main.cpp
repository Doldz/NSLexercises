#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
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

int de_buffon_throu(double L,double D){
   //uso una versione modificata dell'esperimento in cui 
   //non devo usare pi per determinare l'angolo

   double x = rnd.Rannyu(0,L);
   double y = rnd.Rannyu(0,D);

   //implemento anche la nuova condizione di avvenuta intersezione
   if(x*x + pow(D-y,2) <= L*L){
      return 1;
   }else{
      return 0;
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

   const int N = 100;
   const int M = 10000;
   const int L = int(M/N);

   const double D = 2.0;
   const double l = 1.0;

   double sum_prog = 0;
   double su2_prog = 0;

   ofstream data("data");

   for(int i=0; i<=N; i++){
      float sum = 0;
      for(int j = 0; j <= L; j ++){
          sum +=  de_buffon_throu(l,D);
      }

      double pi = (sum/L)*4*D/l;
      sum_prog += pi; //faccio la somma progressiva e calcolo pi con l'esperimento modificato
      su2_prog += pow(pi,2); // faccio la somma progressima dei quadrati
      double err = error(sum_prog/(i+1),su2_prog/(i+1),i); //calcoliamo l'errore con la funzione apposita


      
      data << i*L << " " << (sum_prog/(i+1) )<< " " << err << endl;
      // scriviamo la riga riferita ai primi i blocchi

  }


   


   data.close();
   rnd.SaveSeed();
   return 0;
}