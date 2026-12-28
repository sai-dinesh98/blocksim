#pragma once
#include "block.h"
#include "signal.h"
#include <string>

class Inport: public Block{
    private:
        Signal value_;
    public:
        explicit Inport(std::string name, double value):
            Block(name, "Inport", 0), value_{value}{}
        explicit Inport(std::string name, Signal value):
            Block(name, "Inport", 0), value_(std::move(value)){}

        Signal output() const override;
        void set(Signal value);
};