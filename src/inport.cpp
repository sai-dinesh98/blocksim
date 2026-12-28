#include "inport.h"
#include <stdexcept>
#include <utility>

Signal Inport::output() const{
    return value_;
}

void Inport::set(Signal value){
    if (value.size() != value_.size()){
        throw std::invalid_argument(get_block_name() + ": set() expected width " + std::to_string(value_.size()) +
            ", got " + std::to_string(value.size()));
    }
    value_ = std::move(value);
}