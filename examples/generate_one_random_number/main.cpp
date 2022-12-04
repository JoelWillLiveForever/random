extern "C"
{
#include <random/rand16.h>
#include <random/xor_shift.h>
}
#include <iostream>

int main( int, char ** )
{
    RandomContext64 rctx;
    InitRandomContext64( &rctx );

    next_xs64( &rctx );

    double xs64_random_value = convert_to_double_xs64( &rctx );
    std::cout << "Random value by XorShift64: " << xs64_random_value << std::endl;

    RandomContext1024 rctx_1024;
    InitRandomContext1024( &rctx_1024 );

    next_xs1024( &rctx_1024 );

    double xs1024_random_value = convert_to_double_xs1024( &rctx_1024 );
    std::cout << "Random value by XorShift1024: " << xs1024_random_value << std::endl;

    RandomContext16 rctx_16;
    InitRandomContext16( &rctx_16 );

    next_rand16( &rctx_16 );

    double rand16_random_value = convert_to_double_rand16( &rctx_16 );
    std::cout << "Random value by rand16: " << rand16_random_value << std::endl;

    return 0;
}