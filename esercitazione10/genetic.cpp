#include <iomanip>
#include <iostream>
#include <fstream>
#include <string>
#include <cmath>
#include <mpi.h>
#include <chrono>
#include "random.h"
#include "population.h"

using namespace std;

Random rnd;

int main(int argc, char *argv[]){

   

    MPI_Init(&argc, &argv);

    double t0 = MPI_Wtime();

    int rank, size;
    MPI_Comm_rank(MPI_COMM_WORLD, &rank);
    MPI_Comm_size(MPI_COMM_WORLD, &size);


    int p1, p2; // Read from ../INPUT/Primes a pair of numbers to be used to initialize the RNG
    ifstream Primes("primes32001.in");
    for(int k = 0; k < rank;k++){
        Primes >> p1 >> p2 ;
    } 
    Primes >> p1 >> p2 ;
    Primes.close();
    int seed[4]; // Read the seed of the RNG
    ifstream Seed("seed.in");
    Seed >> seed[0] >> seed[1] >> seed[2] >> seed[3];
    rnd.SetRandom(seed,p1,p2);
    

    //Inizializzo le popolazioni con differenti generatori di numeri casuali
    //le faccio tutte della stessa dimensione, prendendo direttamente dal file di configurazione

    Population POP;
    POP.initialize(rank,&rnd);
    POP.generate_population();

    int steps = POP.get_nsteps();
    int citys = POP.get_ncity();

    int N_migr = POP.get_n_migr();
    // Dichiarazione di variabili per tutti continenti

    double myMeanLoss = 0;
    double myBestLoss = 0;

    //Comincio a far evolvere le mie popolazioni 

    //Per il primo processore faccio anche delle operazioni che ci preparano alla raccolta dei dati

    if(rank==0){
        ofstream bestLoss("output/global_best_loss");
        ofstream meanLoss("output/global_mean_loss");
        
    }


    for(int i = 0 ; i < steps; i++){

        POP.step();
        POP.ranking();

        if((i+1)%N_migr==0 ){
            //Faccio una migrazione di tipo ring

            int target   = (rank + 1) % size;
            int receiver = (rank - 1 + size) % size;

            Path best_path = POP.get_best_path();
            ivec best_order = best_path.get_city_order();
            ivec rec_path(citys);

            // invio e ricevo contemporaneamente
            MPI_Sendrecv(best_order.memptr(), citys, MPI_LONG_LONG_INT, target, 1,
                    rec_path.memptr(), citys, MPI_LONG_LONG_INT, receiver, 1,
                    MPI_COMM_WORLD, MPI_STATUS_IGNORE);

            
            //inizializzo una variabile path da passare a replace_worst()
            Path incoming_path;
            incoming_path.init(citys);
            incoming_path.set_city_order(rec_path);
            POP.replace_worst(incoming_path);
            
            // Riordina la popolazione
            POP.ranking();
            
               
        }

        //Calcolo le metriche e le riporto al primo processore

        myMeanLoss = POP.get_mean_loss()/size;
        myBestLoss = POP.get_best_loss();
        int bestContinent = 0;

        if(rank!=0){
            MPI_Send(&myBestLoss,1,MPI_DOUBLE_PRECISION,0,0,MPI_COMM_WORLD);
            MPI_Send(&myMeanLoss,1,MPI_DOUBLE_PRECISION,0,1,MPI_COMM_WORLD);
        }

        if(rank == 0){
            
            for(int j=1;j<size;j++){
                double recMeanLoss,recBestLoss;
                MPI_Recv(&recBestLoss,1,MPI_DOUBLE_PRECISION,j,0,MPI_COMM_WORLD,MPI_STATUS_IGNORE);
                MPI_Recv(&recMeanLoss,1,MPI_DOUBLE_PRECISION,j,1,MPI_COMM_WORLD,MPI_STATUS_IGNORE);
                myMeanLoss += recMeanLoss;
                //Cerco il cromosoma migliore e mi salvo anche in quale continente si trova
                if(myBestLoss > recBestLoss){
                    myBestLoss = recBestLoss;
                    bestContinent = j;
                }
                 
            }
            if(i%100==0) cout << "Epoca " << i  << endl;
            
            ofstream bestLoss("output/global_best_loss",ios::app);
            ofstream meanLoss("output/global_mean_loss",ios::app);

            bestLoss << i << setw(12) << myBestLoss << setw(12) <<  endl;
            meanLoss << i << setw(12) << myMeanLoss  << setw(12) << endl;

            bestLoss.close();
            meanLoss.close();
        }

        //ricezione del messaggio se sei il migliore
        //il processore/continente con il percorso migliore lo salva all'ultimo passaggio
        if((i == (steps-1))) {
            //all'ultimo step avvisiamo la popolazione che ha il migliore globale di salvare la configurazione
            
            MPI_Bcast(&bestContinent, 1, MPI_INT, 0, MPI_COMM_WORLD);

            if (rank == bestContinent) {
                POP.save_best();
            }
        }       
  

    }

    double t1 = MPI_Wtime();

    if(rank == 0){
        cout << "Tempo di esecuzione " << t1-t0 << endl;
    }
    MPI_Finalize();    
    
    return 0;
}