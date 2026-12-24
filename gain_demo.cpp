#include <iostream>
#include <memory>
#include <cmath>

#include "block.h"
#include "constant.h"
#include "gain.h"
#include "model.h"
#include "function.h"


using namespace std;

int main(){
    try {
        Model m2;

        Block* r2 = m2.add(make_unique<Constant>("r2", 1));
        Block* g2 = m2.add(make_unique<Gain>("g1", 5));
        Block* c = m2.add(make_unique<Function>("cos_theta", [](double u) { return std::cos(u); }));

        r2->describe();
        g2->describe();
        c->describe();

        g2->connect(0, r2);
        c->connect(0, r2);

        cout << "Output of c : " << c->output() << endl;

        return 0;
    }
    catch (const runtime_error& e){
        cerr << e.what() << endl;
        return 1;
    }
}