#include <iostream>
#include <cmath>
#include <fstream>
#include <memory>
#include <stdexcept>

#include "block.h"
#include "model.h"
#include "gain.h"
#include "integrator.h"




int main(){
    try {
        Model m;

        Block* iv = m.add(std::make_unique<Integrator>("iv", 0));
        Block* ix = m.add(std::make_unique<Integrator>("ix", 1));
        Block* g = m.add(std::make_unique<Gain>("g1", -1));
        
        

        g->connect(0, ix);
        iv->connect(0, g);
        ix->connect(0, iv);

        m.validate();

        double t_end = 20;
        double h = 0.01;
        std::ofstream out("oscillator.csv");
        if (!out) throw std::runtime_error("couldnot open oscillator.csv");

        out << "t,x,v\n";
        for (int i = 0; i <= static_cast<int>(std::lround(t_end/h)); i++){
            out << i*h << "," << ix->output().at(0) << "," << iv->output().at(0) << "\n";
            m.step(h);
        }
        return 0;
    }
    catch (const std::exception& e){
        std::cerr << e.what() << std::endl;
        return 1;
    }
    
}