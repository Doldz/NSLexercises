#include "population.h"
#include <iomanip>

void Population :: step(){

    //ordino gli individui in funzione della losss
    ranking();
    //Faccio il crossover su due individui e i figli sostituiranno gli individui peggiori
    
    crossover();
    

    //Faccio delle mutazioni casuali sui figli
    //traslo i figli di una quantità casuale n
    for(int i = 0; i<_n_path; i++){
        if(_rnd.Rannyu()<_P_SH){
            _paths(i).shift(_rnd.Rannyu(1,_n_city-1));
        }else if(_rnd.Rannyu()<_P_IN){
            //inverto m geni da un punto di inizio casuale
            int m = int(_rnd.Rannyu(2,_n_city-1));
            _paths(i).inversion(m,int(_rnd.Rannyu(1,_n_city-2-m)));
        } else if(_rnd.Rannyu()<_P_SW){
            //Applico lo scambio tra due geni
            _paths(i).swap(int(_rnd.Rannyu(1,_n_city)),int(_rnd.Rannyu(1,_n_city)));
        } else if(_rnd.Rannyu()<_P_PER){
            //Applico uno spostamento di m elementi contigui
            int m = int(_rnd.Rannyu(1,_n_city/2.0-1));
            _paths(i).permutation(m,int(_rnd.Rannyu(1,_n_city-2*m)));
        }
    }
        
}

void Population :: crossover(){
    //generiamo un vettore in vui contere la nuova popolazione
    field <Path> _new_paths;
    _new_paths.set_size(_n_path);
    for(int i = 0; i<_n_path; i++){
        _new_paths(i).init(_n_city);
    }

    for(int k = 0; k < _n_path;k +=2){
        //scelgo due cromosomi
        int a = genetic_roulette();
        int b = genetic_roulette();

        //inizzializzo i figli
        Path fig_a;
        Path fig_b;

        fig_a.init(_n_city);
        fig_b.init(_n_city);

        if(_rnd.Rannyu()<_P_C){
            //scelgo un punto di taglio
            int cut = _rnd.Rannyu(1,_n_city-1);

            //ricopio le parti di cromosoma che non vengono modificate
            for(int i = 0; i < cut; i++){        
                fig_a.set_position(i,_paths(a).get_position(i));
                fig_b.set_position(i,_paths(b).get_position(i));      
            }


            //riempio la parte del figlio a seguendo l'ordine del genitore b

            int indexa = cut;
            int indexb = cut;

            for(int i = 0; i < _n_city;i ++){
                int tempa =_paths(b).get_position(i);
                int tempb =_paths(a).get_position(i);
                for(int j = cut; j < _n_city; j++){
                    if(tempa == _paths(a).get_position(j)){
                        fig_a.set_position(indexa,tempa);
                        indexa++; 
                    }
                    if(tempb == _paths(b).get_position(j)){
                        fig_b.set_position(indexb,tempb);
                        indexb++; 
                    }
                }

            }
        }else{
            //se non faccio crossover i figli sono uguali hai genitori
            fig_a = _paths(a);
            fig_b = _paths(b);
        }
        _new_paths(k) = fig_a;
        _new_paths(k+1) = fig_b;

    }
    _paths = _new_paths;

}

int Population :: get_nsteps(){
    return _n_step;
}

int Population :: get_ncity(){
    return _n_city;
}

mat Population :: getcoordinate(){
    return _coordinate;
}

void Population :: initialize(int rank, Random* rnd){  


    //inizializzo il generatore di numeri casuali
    //la variabile i fa cambiare i seed letti
    // e fissa il rank di ogni classe
    _rank = rank;
    _rnd = *rnd;

    //leggo il file di configuarazione e procedo all'inizializzazione
    ifstream cfg("config/config.cfg");
    string prop;
    while ( !cfg.eof() ){
        cfg >> prop;
        if(prop == "FORM"){
            cfg >> _form;
        }else if (prop == "NCITY"){
            cfg >> _n_city;
        }else if (prop == "NPATH"){
            cfg >> _n_path;
        }else if (prop == "STEPS"){
            cfg >>_n_step;
        }else if(prop == "P_C"){ //probabilità di crossover
            cfg >> _P_C;
        }else if (prop == "P_SW"){//probabilità di swap
            cfg >> _P_SW;
        }else if (prop == "P_IN"){ //probabilità di inversione di una parte di path
            cfg >> _P_IN;
        }else if (prop == "P_SH"){ //probabilità di shift
            cfg >>_P_SH;
        }else if (prop == "P_PER"){ //probabilità di permutazione
            cfg >>_P_PER;
        }else if (prop == "POWER"){
            cfg >>_POWER;
        }else if (prop == "NMIGR"){ //passi tra una migrazione e l'altra
            cfg >>_n_migr;
        }
    }
    
    _dists.resize(_n_city,_n_city).zeros();
    _coordinate.resize(2,_n_city);

    //se form = 0 genero le città sulla cfr se è 1 le genero in un quadrato r=l=1
    if(_form == 0){
        for(int i = 0; i < _n_city; i++){
            double temp = _rnd.Rannyu(0,2*M_PI);
            _coordinate(0,i) = cos(temp);
            _coordinate(1,i) = sin(temp);
        }
    }else if(_form == 1){
        for(int i = 0; i < _n_city; i++){
            _coordinate(0,i) = _rnd.Rannyu(0,1);
            _coordinate(1,i) = _rnd.Rannyu(0,1);
        }
    }else if(_form == 2){//carico da un file esterno le coordinate delle città
        ifstream indata("config/cap_prov_ita.dat");
        for(int i = 0; i < _n_city; i++){
            indata >> _coordinate(0,i) ;
            indata >> _coordinate(1,i) ;
        }
    }

    //calcoliamo la matrice delle distanze e poi la passiamo al metodo costo solo quando serve

    for(int i = 0; i < _n_city; i++){
        for(int j = 0; j < _n_city; j++){
            double deltax = _coordinate(0,i)-_coordinate(0,j);
            double deltay = _coordinate(1,i)-_coordinate(1,j);
            _dists(i,j) = pow(deltax,2) + pow(deltay,2);
        }
    }
    
    //inizializzo i percorsi ovvero i cromosomi che formano la mia popolazione

    //inizializzo il field che contiene la popolazione di percorsi
    _paths.set_size(_n_path);
    // inizzializzo il vettore di ranking che contiene la loss
    
    _ranking.zeros(_n_path);

    for(int i = 0; i < _n_path; i++){
        _paths(i).init(_n_city);
    }


}

double Population :: get_best_loss(){
    return _paths(0).get_loss();
}

double Population :: get_mean_loss(){
    double mean = 0;
    for(int i = 0; i < _n_path; i ++){
        mean += _paths(i).get_loss();
    }
    return mean/(double)_n_path ;
}

int Population :: genetic_roulette(){
    int temp =  int(_n_path*pow(_rnd.Rannyu(),_POWER));
    return temp;
}

void Population :: generate_population(){
    //generiamo l'individuo base che poi faremo mutare 
    for(int i = 0; i < _n_city; i++){
        _paths(0).set_position(i,i);
    }

    //generiamo individui mutando quello base
    //N.B. partiamo dall'indice 1 fissiamo la città di partenza per tutti
    for(int i = 0; i < _n_path;i++){
        if(i>0){
            _paths(i)  = _paths(i-1);
        }
        for(int j = 1; j < _n_city; j++){
            int a = int(_rnd.Rannyu(1,_n_city));
            int b = int(_rnd.Rannyu(1,_n_city));
            _paths(i).swap(a,b);
        }
    }
}

void Population ::show_population(int step){
    string file = "output/pop_"+to_string(_rank)+ "_"+to_string(step);
    ofstream pop(file);
    pop << "Epoca : " << step << endl;
    for(int i = 0; i < _n_path; i++){
        
        for(int j = 0; j < _n_city; j++){
            pop << _paths(i).get_position(j) << setw(4) ;
        }

        pop << " check : "<< _paths(i).check() 
            << " loss : " << _ranking(i)
            << endl;
    }
    pop.close();
}

void Population ::show_dists(){
    ofstream dists("output/dists.dat",ios::app);
    for(int i = 0; i < _n_path; i++){
        for(int j = 0; j < _n_path; j++){
            dists << _dists(i,j) << setw(3)  ;
        }
        dists << endl;
    }
    dists.close();
}

void Population :: save_best(){
    string file = "output/best_coordinates";
    ofstream best(file);
    for(int i = 0; i < _n_city; i++){
        int index = _paths(0).get_position(i);
        best  << setw(12) << _coordinate(0,index) 
            << setw(12) << _coordinate(1,index) << endl;
    }
    best.close();
}

void Population :: ranking(){

    //calcolo tutte le loss e le salvo nel registro con 
    //gli inidci dei cromosomi
    for(int i = 0; i < _n_path; i++){
        _ranking(i) = _paths(i).loss(_dists);
    }

    uvec indices = sort_index(_ranking,"ascend");
    //riordino il registro e creo la classifica dei migliori

    field <Path> sorted_paths(_n_path);
    vec sorted_ranking(_n_path);

    for (int i = 0; i < _n_path; ++i){

        sorted_paths(i) = _paths(indices(i)); 
        sorted_ranking(i) = _ranking(indices(i));

    }
    _paths = sorted_paths;
    _ranking = sorted_ranking;
}

//restituisce il miglior Path
const Path Population::get_best_path() const {
    return _paths(0);
}

int Population::get_n_migr()  {
    return _n_migr;
}

void Population::replace_worst(const Path& path) {
    _paths(_n_path-1) = path;
}



