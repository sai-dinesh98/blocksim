#include <iostream>
#include <stdexcept>
#include <cmath>
#include <fstream>

#include "model.h"
#include "block.h"
#include "constant.h"
#include "product.h"
#include "integrator.h"
#include "function.h"



int main(){
    try{
        Model m;

        // parameters
        Block* v = m.add(std::make_unique<Constant>("v", 1.0));
        Block* w = m.add(std::make_unique<Constant>("w", 0.5));

        // Integrators
        Block* th = m.add(std::make_unique<Integrator>("th", 0.0));
        Block* x = m.add(std::make_unique<Integrator>("x", 0.0));
        Block* y = m.add(std::make_unique<Integrator>("y", 0.0));

        // Function Blocks
        Block* cos_th = m.add(std::make_unique<Function>("cos_theta", [] (double t) { return std::cos(t); }));
        Block* sin_th = m.add(std::make_unique<Function>("sin_theta", [] (double t) { return std::sin(t); }));

        // Products
        Block* x_dot = m.add(std::make_unique<Product>("x_dot"));
        Block* y_dot = m.add(std::make_unique<Product>("y_dot"));




        //Connections

        th->connect(0, w);

        cos_th->connect(0, th);
        sin_th->connect(0, th);

        x_dot->connect(0, v);
        x_dot->connect(1, cos_th);

        y_dot->connect(0, v);
        y_dot->connect(1, sin_th);

        x->connect(0, x_dot);
        y->connect(0, y_dot);


        m.validate();

        double t_end = 20;
        double h = 0.01;

        std::ofstream out("robot.csv");
        if (!out) throw std::runtime_error("could not open robot.csv");
        out << "t,x,y,theta\n";
        for (int i = 0; i <= std::lround(t_end / h); i++){
            out << i*h << "," << x->output().at(0) << "," << y->output().at(0) << "," << th->output().at(0) << "\n";
            m.step(h);
        }
        return 0;
    }
    catch (std::exception& e){
        std::cerr << e.what() << std::endl;
        return 1;
    }
}