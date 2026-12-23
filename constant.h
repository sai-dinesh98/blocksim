#pragma once
#include "block.h"

class Constant : public Block{
    double x_;
    public:
        explicit Constant(std::string name, double x) : Block(name, "Constant", 0), x_(x) {}
        double output() const override;
};