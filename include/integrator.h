#pragma once
#include "block.h"

class Integrator : public Block {
    Signal x_;
    Signal dx_;
    public:
        explicit Integrator(std::string name, Signal init_value)
                 : Block(name, "Integrator", 1),
                 x_(std::move(init_value)),
                 dx_(x_.size(), 0.0) {}

        explicit Integrator(std::string name, double init_value)
                 : Block(name, "Integrator", 1),
                 x_{init_value},
                 dx_(1, 0.0) {}
        Signal output() const override;
        void compute() override;
        void update(double) override;
};