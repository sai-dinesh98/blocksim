#include "selector.h"
#include <stdexcept>

Signal Selector::output() const {
    Signal s = input(0);
    Signal selected_signal {};
    selected_signal.reserve(selections_.size());

    for (std::size_t i : selections_){
        if (i >= s.size()){
            throw std::runtime_error("selector "+ get_block_name() + " range given is out of bounds!");
        }
        selected_signal.push_back(s[i]);
    }
    return selected_signal;

}