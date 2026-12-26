#include "signal.h"
#include <stdexcept>

Signal elementwise(const Signal& a, const Signal& b,
            const std::function<double(double, double)>& op,
            const std::string& who){
                
                if (a.size() != b.size()){
                    throw std::runtime_error(who + " : input widths differ ");
                }
                Signal result;
                result.reserve(a.size());
                for (std::size_t i= 0; i < a.size(); ++i){
                    result.push_back(op(a[i], b[i]));
                }   
                return result;
            }