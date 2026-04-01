// Minimal main: not used by OJ tests directly; provides a build target.
#include <iostream>
#include "crossarray.hpp"
int main(){
    sjtu::CrossArray ca(0);
    (void)ca;
    std::cout << "ok\n";
    return 0;
}
