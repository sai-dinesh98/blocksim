#include <iostream>
#include <stdexcept>
#include <memory>
#include <cmath>
#include <functional>
#include "constant.h"
#include "sum.h"
#include "integrator.h"
#include "model.h"
#include "function.h"



using namespace std;
int main(){
    try{
        double x0 = 0;
        double h = 0.1;
        double t_end = 2;
        
        Model m;

        Block* r1 = m.add(make_unique<Constant>("r1", 1.0));
        Block* s1 = m.add(make_unique<Sum>("s1"));
        Block* i1 = m.add(make_unique<Integrator>("i1", x0));

        //cos block
        // Block* c = m.add(std::make_unique<Function>("cos_theta", [](double u) { return std::cos(u);}));

        r1->describe();
        s1->describe();
        i1->describe();


        s1->connect(0, r1);
        s1->connect(1, i1);
        i1->connect(0, s1);

        m.validate();

        for (int i = 0; i <= lround(t_end / h); i++){
            double t = i * h;
            cout << "t : " << t << "\t x : " << i1->output().at(0) << endl;
            m.step(h);
        }
        return 0;
    }
    

    catch(const exception& e){
        cerr << e.what() << endl;
        return 1;
    }
}
