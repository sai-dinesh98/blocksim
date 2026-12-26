#pragma once
#include "block.h"

class Gain : public Block {
    double gain_;
    public:
        explicit Gain(std::string name, double gain) : Block(name, "Gain", 1), gain_(gain) {}
        Signal output() const override;
};