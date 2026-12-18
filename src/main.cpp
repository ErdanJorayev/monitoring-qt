#include "monitor.h"
#include <iostream>

int main()
{
    Monitor test;

    double kek = test.measureCpu();

    std::cout << kek << '\n';


    return 0;
}