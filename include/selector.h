#pragma once
#include "block.h"
#include "signal.h"
#include <stdexcept>


class Selector : public Block {
    std::vector<std::size_t>selections_{};
    public:
        explicit Selector(std::string name, std::vector<std::size_t> selections) 
                    : Block(name, "Selector", 1), selections_{std::move(selections)} {
                        if (selections_.size() == 0){
                            throw std::invalid_argument("no values given to selector : " + get_block_name());
                        }
                    }
        Signal output() const override;
};