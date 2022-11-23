extern "C"
{
#include <random/xor_shift.h>
}
#include <iostream>

int main( int, char ** )
{
    double random_value = next_xs64( 0 ) / ( double )RANDOM_MAX;
    std::cout << "random_value: " << random_value << std::endl;
    return 0;
}