#pragma once
#include "block.h"
#include "signal.h"

class Constant : public Block{
    Signal x_;
    public:
        explicit Constant(std::string name, double x) : Block(name, "Constant", 0), x_{x} {}
        explicit Constant(std::string name, Signal value) : Block(name, "Constant", 0), x_(std::move(value)) {}
        Signal output() const override;
};