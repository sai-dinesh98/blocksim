#include "integrator.h"

double Integrator::output() const{
    return x_;
}

void Integrator::step(double step_size){
    x_ += input(0) * step_size;
}

