#include "block.h"
#include <stdexcept>
#include <iostream>

void Block::connect(size_t port, Block* block){
    inputs_.at(port) = block;
}

Signal Block::input(size_t port) const {
    port_check(port);
    return inputs_.at(port)->output();
}

void Block::describe() const {
    std::cout << "[" << type_ << "] " << name_ <<std::endl;
}

void Block::validate() const {
    for(std::size_t i = 0; i < inputs_.size(); i++){
        port_check(i);
    }
}

void Block::port_check(size_t port) const{
    if (inputs_.at(port) == nullptr){
        throw std::runtime_error(name_ + " Port : " + std::to_string(port) + " is not connected!");
    }
}

const std::string& Block::get_block_name() const {
    return name_;
}