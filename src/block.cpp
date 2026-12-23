#include "block.h"
#include <stdexcept>
#include <iostream>

void Block::connect(int port, Block* block){
    inputs_.at(port) = block;
}

double Block::input(int port) const {
    if (inputs_.at(port) == nullptr){
        throw std::runtime_error(name_ + " Port : " + std::to_string(port) + " is not connected!");
    }
    return inputs_.at(port)->output();
}

void Block::describe() const {
    std::cout << "[" << type_ << "] " << name_ <<std::endl;
}