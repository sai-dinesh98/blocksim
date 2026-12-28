#include "model.h"



void Model::step(double step_size){
    for (auto& block : blocks_){
        block->compute();
    }
    for (auto& block : blocks_){
        block->update(step_size);
    }
}

void Model::validate() const{
    for (const auto& block: blocks_){
        block->validate();
    }
}