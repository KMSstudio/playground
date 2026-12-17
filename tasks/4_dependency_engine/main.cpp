// main.cpp

#include <iostream>
#include "ComputationEngine.hpp"

int main(void) {
    ComputationEngine ce(5);
    ce.set_constant(0, 1);
    ce.set_formula(1, 0, {{0, 1}});
    ce.set_formula(2, 0, {{0, 1}});
    ce.set_formula(3, 0, {{1, 1}, {2, 1}});
    ce.set_formula(4, 0, {{3, 1}});
    ce.print();
    ce.set_formula(0, 2, {});
    ce.print();
    ce.set_formula(2, 0, {{0, 2}});
    ce.print();
    return 0;
}
