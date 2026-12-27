#include <iostream>
#include "model.h"
#include "constant.h"
#include "gotogoal.h"
#include "selector.h"
#include "integrator.h"
#include "function.h"
#include "product.h"

#include <cmath>
#include <memory>
#include <stdexcept>
#include <fstream>


int main(){
    try{
        Model m;

        Block* controller = m.add(std::make_unique<GotoGoal>("Goal Controller",2, 0.5, 1, 0.05));
        // parameters
        Block* v = m.add(std::make_unique<Selector>("v",std::vector<std::size_t>{0}));
        Block* w = m.add(std::make_unique<Selector>("w",std::vector<std::size_t>{1}));

        Block* goal = m.add(std::make_unique<Constant>("goal", Signal{-3.0, -0.1, 0.0}));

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
        controller->connect(0, x);
        controller->connect(1, y);
        controller->connect(2, th);
        controller->connect(3, goal);

        v->connect(0, controller);
        w->connect(0, controller);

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

        std::ofstream out("path.csv");
        if (!out) throw std::runtime_error("couldnot open path.csv");
        out << "t,x,y,theta,v,w\n";
        for (int i = 0; i <= static_cast<int>(std::lround(t_end/h)); i++){
            out << i*h << "," << x->output().at(0) << "," << y->output().at(0) << "," << th->output().at(0) << "," << v->output().at(0) << "," << w->output().at(0)<<"\n";
            m.step(h);
        }
    }

    catch (std::exception& e){
        std::cerr << e.what() << std::endl;
        return 1;
    }

}