#pragma once
#include "block.h"

class Integrator : public Block {
    double x_;
    public:
        explicit Integrator(std::string name, double init_value) : Block(name, "Integrator", 1), x_(init_value){}
        double output() const override;
        void step(double step_size) override;
};