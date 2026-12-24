#include "function.h"

double Function::output() const {
    return f_(input(0));
}