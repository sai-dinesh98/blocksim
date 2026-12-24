#pragma once
#include "block.h"

class Integrator : public Block {
    double x_;
    double dx_{0};
    public:
        explicit Integrator(std::string name, double init_value) : Block(name, "Integrator", 1), x_(init_value){}
        double output() const override;
        void compute() override;
        void update(double) override;
};