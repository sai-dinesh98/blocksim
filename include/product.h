#pragma once
#include "block.h"

class Product : public Block {
    public:
        explicit Product(std::string name) : Block(name, "Product", 2) {}
        Signal output() const override;
};