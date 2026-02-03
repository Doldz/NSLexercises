#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include "random.h"

using namespace std;

Random rnd;

double GBM_continous(double S_0, double sigma, double mu, double t){
   double W = rnd.Gauss(0,t);


   return S_0 * exp((mu-0.5*sigma*sigma)*t+sigma*W);
}

double GBM_discreet(double S_0, double sigma, double mu, double T, int N){

   double dt = T/N;

   double S_i = S_0;


   for(int j = 0 ; j <= N; j++){

      double Z = rnd.Gauss(0,1);

      S_i = S_i * exp((mu-0.5*sigma*sigma)*dt+sigma*Z*sqrt(dt));

   }

   return S_i ;

   
}

double error(float av,float av2,int n){ //funzione che calcola lo scarto quadratico medio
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

   const int M = 10000;  //numero di iteazioni
   const int N = 100;   //numero di blocchi per il data blocking
   const int L = int(M/N); //lunghezza dei blocchi

   
   //costanti economiche
   const double S_0 = 100; //initial stock price
   const double T = 1.0; //deliveri time
   const double K = 100; //strike price
   const double r = 0.1;   //risk free interest
   const double sigma = 0.25; //volatility

   double sum_prog = 0 ;
   double sum2_prog = 0;

   double sum1_prog = 0 ;
   double sum12_prog = 0;


   ofstream call("call");
   
   ofstream put("put");


   ofstream call_discreet("call_discreet");
   
   ofstream put_discreet("put_discreet");

   for(int i=0; i<=N; i++){

      double sum = 0;
      double sum1 = 0;

   
      for(int j = 0; j <=L; j ++){

         double profit = exp(-r*T)*(GBM_continous(S_0,sigma,r,T)-K);

         sum += max(profit,0.);//call option price at t = 0
         sum1 += max(-profit,0.);//put option price at t = 0

      
      }

      sum_prog += sum/L;
      sum2_prog += pow(sum/L,2);

      double err = error(sum_prog/(i+1),sum2_prog/(i+1),i);

      call << i << " " << sum_prog/(i+1) << " " << err << endl;


      sum1_prog += sum1/L;
      sum12_prog += pow(sum1/L,2);

      double err1 = error(sum1_prog/(i+1),sum12_prog/(i+1),i);

      put << i << " " << sum1_prog/(i+1) << " " << err1 << endl;


   }

   //parte discreta del calcolo
   //eseguiamo
   const double Y = 100; //numero di sotto intervalli in cui dividiamo [0,T]
   const double A = 100; //decidiamo la lunghezza dei blocchi arbitrariamente

   sum1_prog = 0;
   sum12_prog = 0;
   sum_prog = 0;
   sum2_prog = 0;


   for(int i = 0; i<= N; i++){
      
      double sum = 0;
      double sum1 = 0;

      for(int j = 0; j <= L; j++){

         double S_temp = GBM_discreet(S_0,sigma,r,T,Y);


         double profit  = exp(-r*T)*(S_temp - K );

         sum += max(profit,0.);//call option price at t = 0
         sum1 += max(-profit,0.);//put option price at t = 0

      }


      sum_prog += sum/L;
      sum2_prog += pow(sum/L,2);

      double err = error(sum_prog/(i+1),sum2_prog/(i+1),i);

      call_discreet << i << " " << sum_prog/(i+1) << " " << err << endl;


      sum1_prog += sum1/L;
      sum12_prog += pow(sum1/L,2);

      double err1 = error(sum1_prog/(i+1),sum12_prog/(i+1),i);

      put_discreet << i << " " << sum1_prog/(i+1) << " " << err1 << endl;

   }
   

   call.close();  
   put.close();  
   call_discreet.close();  
   put_discreet.close(); 
  
   rnd.SaveSeed();
   return 0;
}