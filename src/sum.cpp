#include "sum.h"



Signal Sum::output() const{
    return elementwise(input(0), input(1), [](double x, double y){return x-y;}, get_block_name());
}
