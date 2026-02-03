#ifndef __Path__
#define __Path__

#include <armadillo>
#include "random.h"

using namespace arma;

class Path{

    private:
        int _n_dim = 2;
        int _n_city;
        double _loss;
        ivec _city_order;
        
    public:
        void init(int);
        bool check();
        double get_position(int);
        double get_loss();
        double loss(mat &);
        void set_position(int, int);
        void swap(int,int);
        void shift(int);
        void permutation(int,int);
        void inversion(int, int);
        const ivec get_city_order() const;
        void set_city_order(const ivec& v);        

};

#endif 