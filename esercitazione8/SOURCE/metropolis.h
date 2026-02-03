#ifndef __metropolis__
#define __metropolis__


#include <vector>
#include <cmath>
#include <fstream>

#include "random.h"
#include "functions.h"

using namespace std;

class integral{

  public:
	integral(Random *rand, double step){
		m_Rand = rand;
		m_step=step;
	};
	~integral(){};
	double blckIntegrate(int n_blck, int n_steps,function& f, function& dist );
	double blckIntegrate(int n_blck, int n_steps,function& f, function& dist, double& err );
	double integrate(int npoints,function& ,function& );
	double integrate(int npoints, function& f, function& dist,ofstream& sampling);//integra e mi restituisce anche il campionamento di psi2
	double move(double x, const function& dist);
	void reset();


	void set_step(double step);


	const double get_acceptancerate();
	const double get_usedstep();

  private:
	Random *m_Rand;
	double m_step,m_usedstep;
	double stepAttempt;
	int attempted, accepted;
	double intMedia;
};

#endif 