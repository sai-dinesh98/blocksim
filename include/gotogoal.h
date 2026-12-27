#pragma once
#include "block.h"
#include <stdexcept>

class GotoGoal: public Block {
    double kw_;
    double kv_;
    double vmax_;
    double tolerance_;

    public:
        explicit GotoGoal(std::string name, double kw, double kv, double vmax, double tolerance):
            Block(name, "GoToGoal", 4), kw_(kw), kv_(kv), vmax_(vmax), tolerance_(tolerance) {
                if (vmax_ <= 0){
                    throw std::invalid_argument("block : " + get_block_name() + "parameter vmax should be greater than 0!");
                }
                if (tolerance_ <= 0){
                    throw std::invalid_argument("block : " + get_block_name() + "parameter tolerance should be greater than 0!");
                }
            }
        Signal output() const override;
};