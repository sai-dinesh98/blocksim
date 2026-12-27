#include "gotogoal.h"
#include <stdexcept>
#include <cmath>



Signal GotoGoal::output() const{
    Signal x = input(0);
    Signal y = input(1);
    Signal theta = input(2);
    Signal goal = input(3);

    //port width checks
    if ((x.size() != 1) || (y.size() != 1) || (theta.size() != 1)){
        throw std::invalid_argument("one of inputs from 1 to 3 for block " + get_block_name() + " has incompatible widths");
    }
    if (goal.size() != 2){
        throw std::invalid_argument("parameter input goal for block : "+ get_block_name() + " is not 2");
    }

    double dx{goal.at(0) - x.at(0)};
    double dy{goal.at(1) - y.at(0)};
    double rho{std::sqrt(std::pow(dx, 2) + std::pow(dy, 2))}; // distance from the goal
    double v{};
    
    double theta_g {std::atan2(dy, dx)};
    double theta_e = theta_g - theta.at(0);
    theta_e = std::atan2(std::sin(theta_e), std::cos(theta_e));
    double omega{};
    if (rho > tolerance_){
        v = std::min(kv_ * rho, vmax_);
        omega = kw_ * theta_e;
    }
    Signal output_signal{v, omega};
    return output_signal;    
    
}