#pragma once
#include <vector>
#include <memory>
#include "block.h"


class Model{
    std::vector<std::unique_ptr<Block>> blocks_;
    public:
        Block* add(std::unique_ptr<Block> block);
        void step(double);
        void validate() const;
};