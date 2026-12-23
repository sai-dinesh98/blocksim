#include "model.h"

Block* Model::add(std::unique_ptr<Block> block){
    blocks_.push_back(std::move(block));
    return blocks_.back().get();
}