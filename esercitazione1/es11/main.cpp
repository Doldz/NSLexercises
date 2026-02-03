

#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include "random.h"

using namespace std;

float error(float av,float av2,int n){ //funzione che calcola lo scarto quadratico medio
    if(n <= 0){
        return 0; //escludiamo il caso del primo blocco perchè non ha senso applicare la formula classica
    }else{
        return sqrt((av2-pow(av,2))/n);
    }
}

float chi2(float obs, float exp){
    return pow(obs-exp,2)/exp;
}
 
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


    ofstream data1("data1");
    ofstream data2("data2");
    ofstream data3("data3");

    const int M = 100000; // numero di punti generati
    const int N = 100; // numero di blocchi
    const int L = int(M/N); // lunghezza di ogni blocco
    double sum_prog = 0;
    double su2_prog = 0;

    double sum2_prog = 0;
    double su22_prog = 0;
   


    for(int i=0; i<=N; i++){
        float sum1 = 0;
        float sum2 = 0;
        for(int j = 0; j <=L; j ++){
            float r = rnd.Rannyu();
            sum1 +=  r;
            sum2 += pow(r-0.5,2);
        }
        sum_prog += (sum1/L); //faccio la somma progressiva delle medie delle medie
        su2_prog += pow(sum1/L,2); // faccio la somma progressima dei quadrati delle medie
        <c>

        sum2_prog += (sum2/L); //faccio la somma progressiva della varianza delle medie
        su22_prog += pow(sum2/L,2); // faccio la somma progressima dei quadrati delle varianze
        double err2 = error(sum2_prog/(i+1),su22_prog/(i+1),i); //calcoliamo l'errore con la funzione apposita

        
        data1 << i*L << " " << (sum_prog/(i+1) )<< " " << err << endl;
        // scriviamo la riga riferita ai primi i blocchi
        data2 << i*L << " " << (sum2_prog/(i+1) )<< " " << err2 << endl;
        // scriviamo la riga riferita ai primi i blocchi

    }


    //procediamo al calcolo del chi2 sull intervallo [0,1] suddiviso in M sotto intervalli 
    //per P volte generando ogni volta N numeri casuali tra [0,1]
    const int m = 100; //numero di sotto intervalli in cui è suddiviso [0,1] dove calcolare chi2
    const int n = 10000; //numeri genrati ad ogni itearazione


    int P = 100; // numero di volte che voglio vatulare il chi2 ovvero il numero di volte che voglio generare la sequenza
    

    for(int i = 0; i <= P; i++){
        double chi_2 = 0;
        int counts[m]={};
        for(int j = 0; j <= n; j++){
            // Genera n numeri pseudo-casuali e conta in quali sotto-intervalli cadono
        
            double r = rnd.Rannyu(); // Genera un numero casuale in [0, 1)
            int bin = int(r * m); // Determina il sotto-intervallo
            counts[bin]++;
        
        }
        double expected = n/m;
        for (int i = 0; i < m; ++i) {
            chi_2 += chi2(counts[i],expected);
        }


        data3 << i << " " << chi_2 << " " << endl;
        // scriviamo sul file il risultato del chi2 per la i esima iterazione

    }




    data1.close();
    data2.close();
    data3.close();


    return 0;


}