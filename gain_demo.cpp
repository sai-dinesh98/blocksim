#include <iostream>
#include <memory>
#include <cmath>

#include "block.h"
#include "constant.h"
#include "gain.h"
#include "model.h"
#include "function.h"
#include "product.h"
#include "selector.h"


using namespace std;

int main(){
    try {
        Model m;
        
        Block* c = m.add(make_unique<Constant>("c1", Signal{10, 20, 30}));
        Block* s = m.add(make_unique<Selector>("s1", vector<size_t>{2, 5}));

        s->connect(0, c);

        m.step(0.1);

        for(double v : s->output()){
            cout << "result : " << v << "\t";
        }
        cout << "\n";
        

        return 0;
    }
    catch (const std::exception& e){
        cerr << e.what() << endl;
        return 1;
    }
}