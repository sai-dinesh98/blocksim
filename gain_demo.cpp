#include <iostream>
#include <memory>
#include <cmath>
#include <utility>

#include "block.h"
#include "constant.h"
#include "gain.h"
#include "model.h"
#include "function.h"
#include "product.h"
#include "selector.h"
#include "inport.h"


using namespace std;

int main(){
    try {
        Model m;
        
        
        Inport* in1 = m.add(std::make_unique<Inport>("in1", 2.0));
        Block* g = m.add(make_unique<Gain>("g1", 5.0));
        

        in1->set({5.0, 3.0});
        
        g->connect(0, in1);

        

        m.step(0.1);

        cout << g->output().at(0) << endl;
        

        return 0;
    }
    catch (const std::exception& e){
        cerr << e.what() << endl;
        return 1;
    }
}