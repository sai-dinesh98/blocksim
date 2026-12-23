#include "block.h"
#include <stdexcept>
#include <iostream>

void Block::connect(size_t port, Block* block){
    inputs_.at(port) = block;
}

double Block::input(size_t port) const {
    if (inputs_.at(port) == nullptr){
        throw std::runtime_error(name_ + " Port : " + std::to_string(port) + " is not connected!");
    }
    return inputs_.at(port)->output();
}

void Block::describe() const {
    std::cout << "[" << type_ << "] " << name_ <<std::endl;
}

void Block::validate() const {
    for(std::size_t i = 0; i < inputs_.size(); i++){
        if (inputs_.at(i) == nullptr){
            throw std::runtime_error(name_ + " Port : " + std::to_string(i) + " is not connected!");
        }
    }
}