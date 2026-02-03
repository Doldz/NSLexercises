#ifndef __Population__
#define __Population__

#include <iostream>

#include "path.h"
#include "random.h"

using namespace std;
using namespace arma;

class Population {

    private:
        const int _n_dim = 2;
        int _rank; //numero del processore/continente
        double _P_C,_P_SW,_P_SH,_P_PER,_P_IN;
        int _n_path;
        int _n_city;
        int _n_step;
        int _n_migr; //passi tra una migrazione e l'altra
        int _form; //permette di sceglie tra circonferenza, quadrato e posizioni caricate da un file
        field <Path> _paths;// vettore che contiene la popolazione
        mat _coordinate; //coordinate delle 
        vec _ranking; // vettore della loss
        mat _dists; //matrice delle distanze tra le città
        Random _rnd; //generatore casuale
        double _POWER; //esponente della potenza per la genetic roulette
        
    public:
        void initialize(int,Random*);
        void show_population(int);
        mat getcoordinate();
        const Path get_best_path() const;
        void generate_population();
        void ranking();
        void show_dists();
        void step();
        void save_best();
        int genetic_roulette();
        int get_nsteps();
        int get_ncity();
        int get_n_migr();
        void crossover();
        double get_best_loss();
        double get_mean_loss();
        void replace_worst(const Path&);
    
};

#endif