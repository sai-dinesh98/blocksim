#pragma once
#include <vector>
#include <functional>
#include <string>

using Signal = std::vector<double>;

Signal elementwise(const Signal& a, const Signal& b,
                    const std::function<double(double, double)>& op,
                    const std::string& who);