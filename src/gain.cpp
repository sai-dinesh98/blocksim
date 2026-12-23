#include "gain.h"

double Gain::output() const{
    return input(0) * gain_;
}

