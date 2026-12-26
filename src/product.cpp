#include "product.h"


Signal Product::output() const {
    return elementwise(input(0), input(1), [](double x, double y){return x * y; }, get_block_name());
}