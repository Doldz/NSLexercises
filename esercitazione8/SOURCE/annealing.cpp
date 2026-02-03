#include <iostream>
#include <fstream>
#include <iomanip>

#include "annealing.h"


using namespace std;

float error(float av,float av2,int n){ //funzione che calcola lo scarto quadratico medio
   if(n <= 0){
       return 0; //escludiamo il caso del primo blocco perchè non ha senso applicare la formula classica
   }else{
       return sqrt((av2-pow(av,2))/n);
   }
} 

void annealing::optimize(){

    ofstream intvalue("../OUTPUT/optimization_integrals.dat"); //salvo gli integrali migliori per ogni passo di temperatura
    ofstream paravalue("../OUTPUT/optimization_parameters.dat"); // salvo i parametri per ogni passo di temperatura

    integral integ(m_Rand,1);
    psi2 wavefunction2(m_mu,m_sigma);
    hamiltonian psiH(m_mu,m_sigma);
    blockcounter = 0;

    oldintvalue=integ.blckIntegrate(m_n_blocks,m_n_steps,psiH,wavefunction2);

    while(T > T_f){
        accepted = 0;
        attempted = 0;
        do{ //ciclo sul numero massimo ti tentativi per passo di temperatura
            do{ // ciclo
                attempted++;
                //genero le nuove possizioni nello spazio dei parametri
                newmu=m_mu+m_Rand->Rannyu(-mustep,mustep);
                newsigma=m_sigma+m_Rand->Rannyu(-sigmastep,sigmastep);
                //controllo e ricalcolo sigma in modo che sia sempre positiva
                while(newsigma<0) newsigma=m_sigma+m_Rand->Rannyu(-sigmastep,sigmastep);

                wavefunction2.set_mu_sigma(newmu,newsigma);
                psiH.set_mu_sigma(newmu,newsigma);
                //calcolo il valore medio dell'hamiltoniana
                newintvalue=integ.blckIntegrate(m_n_blocks,m_n_steps,psiH,wavefunction2);
                extraction = m_Rand->Rannyu();

                //faccio un controllo su newintvalue se ho dei parametri che mi danno un energia molto minore di quella del potenziale li scarto
                
            }while((extraction>=exp(-beta*(newintvalue-oldintvalue)) or newintvalue < - 2) and attempted < n_max);

            if(extraction < exp(-beta*(newintvalue-oldintvalue)) or newintvalue>-2){
                accepted++;
                m_mu=newmu;
                m_sigma=newsigma;
                oldintvalue=newintvalue;
            }
        }while(attempted < n_max);

        cout << "Block: " << blockcounter << endl << "T= " << T  << " Acceptance rate = ";
        cout << accepted/(double)attempted << endl;
        double integ_error = 0.0;

        double integ_value=integ.blckIntegrate(m_n_blocks,m_n_steps,psiH,wavefunction2,integ_error);

        intvalue << setw(12)<< blockcounter << setw(12) << T << setw(12) << integ_value << setw(12) << integ_error << endl;
        paravalue << setw(12)<< blockcounter << setw(12) << T << setw(12) << m_mu << setw(12) << m_sigma << endl;
        
        //aggiorno i passi per avvicinarmi ad una percentuale di accettazione mosse del 50%
        sigmastep*=(1+1.9*(accepted/(double)attempted-0.5));
        mustep*=(1+1.9*(accepted/(double)attempted-0.5));
    
        blockcounter++;
        //aggionro la posizione con una progressione
        T*=0.75;
        beta = 1/T;
    }
    

    //salvo l'integrale del miglior campionamento

    wavefunction2.set_mu_sigma(newmu,newsigma);
    psiH.set_mu_sigma(newmu,newsigma);
    ofstream best_integral("../OUTPUT/best_parameter_integral.dat");
    ofstream sampling("../OUTPUT/sampling_psi2.dat");

    double sum_prog = 0;
    double sum2_prog = 0;

    for(int i=0; i<=m_n_blocks; i++){

        double integral = integ.integrate(m_n_steps,psiH,wavefunction2,sampling);
         
        sum_prog += integral;
        sum2_prog += pow(integral,2);

        double err = error(sum_prog/(i+1),sum2_prog/(i+1),i);

        best_integral << setw(12) << i << setw(12) << (sum_prog/(i+1) )<< setw(12) << err << setw(12) << endl;
   }


    sampling.close();
    best_integral.close();
    intvalue.close();
    paravalue.close();

}