#include <iostream>
#include <memory>
#include <cmath>

#include "block.h"
#include "constant.h"
#include "gain.h"
#include "model.h"
#include "function.h"
#include "product.h"


using namespace std;

int main(){
    try {
        Model m2;

        Block* r2 = m2.add(make_unique<Constant>("r2", 2));
        Block* r3 = m2.add(make_unique<Constant>("r2", 3));
        Block* g2 = m2.add(make_unique<Gain>("g1", 5));
        Block* c = m2.add(make_unique<Function>("cos_theta", [](double u) { return std::cos(u); }));
        Block* p1 = m2.add(make_unique<Product>("multiply"));

        p1->connect(0, r2);
        p1->connect(1, r3);

        r2->describe();
        g2->describe();
        c->describe();

        g2->connect(0, r2);
        c->connect(0, r2);

        std::cout << "Output of p : " << p1->output().at(0) << endl;

        return 0;
    }
    catch (const std::exception& e){
        cerr << e.what() << endl;
        return 1;
    }
}