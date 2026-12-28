#pragma once
#include <vector>
#include <memory>
#include "block.h"


class Model{
    std::vector<std::unique_ptr<Block>> blocks_;
    public:
        template <typename T>
        T* add(std::unique_ptr<T> block){
            T* raw = block.get();
            blocks_.push_back(std::move(block));
            return raw;
        }
        void step(double);
        void validate() const;
};