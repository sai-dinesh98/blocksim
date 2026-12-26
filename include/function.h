#pragma once
#include "block.h"
#include <functional>
#include <stdexcept>

class Function : public Block{
    std::function<double(double)> f_;
    public:
        explicit Function(std::string name, std::function<double(double)> f) : Block(name, "Function", 1), f_(std::move(f)) {
            if (!f_) throw std::invalid_argument("Function Block '"+ name + "' was given empty function");
        }
        Signal output() const override;
};