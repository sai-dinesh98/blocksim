#include "gain.h"


Signal Gain::output() const{
    Signal s = input(0);
    for (double& v : s){
        v *= gain_;
    }
    return s;
}

