#include "integrator.h"

double Integrator::output() const{
    return x_;
}

void Integrator::compute(){
    dx_ = input(0);
}
void Integrator::update(double h){
    x_ += dx_ * h;
}