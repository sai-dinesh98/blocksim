#pragma once
#include "block.h"

class Sum : public Block {
    public:
        explicit Sum(std::string name): Block(name, "Sum", 2){}
        Signal output() const override;
};