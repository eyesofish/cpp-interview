#include <iostream>
#include "box.h"

int main() {
    Box<int> a(10);
    a.display();
    
    Box<double> b(3.14);
    b.display();
    
    return 0;
}