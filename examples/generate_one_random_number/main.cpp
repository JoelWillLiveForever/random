extern "C"
{
#include <random/xor_shift.h>
}
#include <iostream>

int main( int, char ** )
{
    RandomContext64 rctx = InitRandomContext64();
    next_xs64( &rctx );

    double xs64_random_value = convert_to_double_xs64( &rctx );
    std::cout << "Random value by XorShift64: " << xs64_random_value << std::endl;

    RandomContext1024 rctx_1024 = InitRandomContext1024();
    next_xs1024( &rctx_1024 );

    double xs1024_random_value = convert_to_double_xs1024( &rctx_1024 );
    std::cout << "Random value by XorShift1024: " << xs1024_random_value << std::endl;

    FreeRandomContext1024( &rctx_1024 );
    return 0;
}