#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include "random.h"

using namespace std;

Random rnd;

// funzione che valuta l'integrale montecarlo con un sampling uniforme
double MC1DIntegralUniform(double *ext, double (*f)(double)){
   double a = ext[0];
   double b = ext[1];
   
   return f(rnd.Rannyu(a,b));
}

float error(float av,float av2,int n){ //funzione che calcola lo scarto quadratico medio
   if(n <= 0){
       return 0; //escludiamo il caso del primo blocco perchè non ha senso applicare la formula classica
   }else{
       return sqrt((av2-pow(av,2))/n);
   }
}

double MC1DIntegralImportance(double *ext, double (*f)(double), double (*pdf)(double)){ 

   double r = rnd.AcceptReject(pdf,ext);

   return f(r)/pdf(r);

}

double pdf1(double x){

   return 2-2*x;
}

double pdf(double x){
   return 1/(M_PI*0.5 - pow(M_PI,3)/48)*(M_PI*0.5-pow(M_PI,3)*x*x/16);

}

//funzione che restituisce il valore dell'integranda in un dato punto
double function(double x){
   return M_PI*0.5*cos(M_PI*x*0.5);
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

   const int M = 100000;  //numero di iteazioni
   const int N = 100;   //numero di blocchi per il data blocking
   const int L = int(M/N); //lunghezza dei blocchi
   double extrems[] = {0,1};

  

   double sum_prog = 0;
   double sum2_prog = 0;

   double sum1_prog = 0;
   double sum12_prog = 0;

   ofstream data("data");
   ofstream data1("data1");



   for(int i=0; i<=N; i++){

      double sum = 0;
      double sum1 = 0;
      
      for(int j = 0; j <=L; j ++){
         sum += MC1DIntegralUniform(extrems,function);
         sum1 += MC1DIntegralImportance(extrems,function,pdf1);
      }

      sum_prog += sum/L;
      sum2_prog += pow(sum/L,2);

      sum1_prog += sum1/L;
      sum12_prog += pow(sum1/L,2);



      double err = error(sum_prog/(i+1),sum2_prog/(i+1),i);

      data << i*L << " " << (sum_prog/(i+1) )<< " " << err << endl;

      double err1 = error(sum1_prog/(i+1),sum12_prog/(i+1),i);

      data1 << i*L << " " << (sum1_prog/(i+1) )<< " " << err1 << endl;

   }

   

   data.close();
   data1.close();
   
   rnd.SaveSeed();
   return 0;
}