#include "integrator.h"
#include <stdexcept>

Signal Integrator::output() const{
    return x_;
}

void Integrator::compute(){
    
    dx_ = input(0);
    if (x_.size() != dx_.size()){
        throw std::runtime_error("The states and inputs are of different lenghths for " + get_block_name());
    }
}
void Integrator::update(double h){
    for (std::size_t i = 0; i < x_.size(); i++){
        x_[i] += dx_[i] * h;
    }
}