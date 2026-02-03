#include <iostream>
#include <vector>

#include "path.h"

using namespace std;

void Path :: init(int num_city){
    _n_city = num_city;
    _city_order.resize(_n_city);
    _loss = 0;

}

bool Path :: check(){ //Operatore che controlla che non si passi da una città due volte tranne per la prima
    for(int i = 1; i < _n_city ;i++){
        for(int j = 1; j < i; j++){
            if(_city_order(i) == _city_order(j)){
                return false;
            }
        }
    }
    return true;
}

// Operatore per assegnare ad una posizione ordinata sul cromosoma un valore codificato
//associato alle città nell'ordine orginale
void Path :: set_position(int pos,int city){
    _city_order(pos) = city;
}

//Operatore che ritorna il valore in una posizione sul cromosoma
double Path :: get_position(int x){
    return  _city_order(x);
}

//Operatore che mi restituisce il percorso del cromosoma
const ivec Path::get_city_order() const {
    return _city_order;
}


//Operatore che riceve il percorso e lo sostituisce a quello presente nel cromosoma
void Path::set_city_order(const ivec& v) {
    _city_order = v;
}

//Operatore per scambare di posizione due città su un cromosoma

void Path :: swap(int a, int b){
    int temp = _city_order(a);
    _city_order(a) = _city_order(b);
    _city_order(b) = temp;

}

//operatore di slittamento 
void Path :: shift(int n){
    int index;
    ivec temp(_n_city,fill::zeros);
    temp(0) = _city_order(0);
    for(int i = 1; i <_n_city; i++){
        if((i+n)>(_n_city-1)){
            index = (i+n)%(_n_city-1);
        }else{
            index = i+n;
        }
        temp(index) = _city_order(i);
    }
    _city_order = temp;
}
//Operatore che fa la permutazione di m elementi con m elementi contigui

void Path :: permutation(int m, int init){
    for(int i = 0; i < m ; i++){
        this->swap(init,init+m);
    }
}

//Operatore che fa l'inversione di m elementi tranne 0

void Path :: inversion(int m, int init ){
    int temp;
    for(int i = 1;i < int(m/2.0); i++){
        temp = _city_order(init +i);
        _city_order (init + i) = _city_order(init + m-i);
        _city_order(init+m-i) = temp;
    }
}

//Funzione che calcola la loss function per l'ordinamento
//  e l'identificazione dei soggetti migliori

double Path :: loss(mat &dists){
    _loss = 0;
    for(int i = 1; i < _n_city; i++){
        _loss += dists(_city_order(i-1),_city_order(i));
    }
    _loss += dists(0,_n_city-1);
    
    return _loss;
}

double Path :: get_loss(){
    return _loss;
}

