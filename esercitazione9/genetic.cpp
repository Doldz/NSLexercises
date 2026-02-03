#include <iomanip>
#include <fstream>
#include <string>
#include <cmath>
#include "random.h"
#include "population.h"

using namespace std;

int main(int argc, char *argv[]){

   

    Population POP;
    POP.initialize();
    
    int steps = POP.get_nsteps();
    int citys = POP.get_ncity();
    mat coord = POP.getcoordinate();

    //stampo le coordinate delle città nell'ordine iniziale di generazione

    ofstream coordinate("output/coordinate.xy");
    ofstream bestLoss("output/best_loss");
    ofstream meanLoss("output/mean_loss");

    for(int i = 0; i < citys; i++){
        coordinate  << setw(12) << coord(0,i) 
                    << setw(12) << coord(1,i) << endl;
    }   

    coordinate.close();



    //genero la popolazione iniziale

    POP.generate_population();

    

    POP.show_population(0);

    cout << "Passi da fare " << steps <<endl;

    for(int i = 0;i < steps; i++){
        POP.step();
        POP.ranking();
        bestLoss << i << " " << POP.get_best_loss() << endl;
        meanLoss << i << " " << POP.get_mean_loss() << endl;
    }
    
    POP.ranking();

    POP.show_population(steps);

    POP.save_best();

    

    cout << "finito" <<endl;
    
    
    return 0;
}