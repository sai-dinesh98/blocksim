#include "function.h"

Signal Function::output() const {
    Signal s = input(0);
    for (double& v : s){
        v = f_(v);
    }

    return s;
}