#include <iostream>
#include <memory>

#include "block.h"
#include "constant.h"
#include "gain.h"
#include "model.h"


using namespace std;

int main(){
    try {
        Model m2;

        Block* r2 = m2.add(make_unique<Constant>("r2", 1));
        Block* g2 = m2.add(make_unique<Gain>("g1", 5));

        r2->describe();
        g2->describe();

        g2->connect(0, r2);

        cout << "Output of gain : " << g2->output() << endl;

        return 0;
    }
    catch (const runtime_error& e){
        cerr << e.what() << endl;
        return 1;
    }
}