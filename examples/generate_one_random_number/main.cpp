extern "C"
{
#include <random/rand.h>
#include <random/xor_shift.h>
#include <random/converter.h>
}
#include <iostream>

int main( int, char ** )
{
    // XorShift64
    RandomContext64 rctx;
    InitRandomContext64( &rctx );

    next_xs64( &rctx );

    double xs64_random_value = convert_to_double_64( &rctx );
    std::cout << "Random value by XorShift64: " << xs64_random_value << std::endl;

    // XorShift1024
    RandomContext1024 rctx_1024;
    InitRandomContext1024( &rctx_1024 );

    next_xs1024( &rctx_1024 );

    double xs1024_random_value = convert_to_double_xs1024( &rctx_1024 );
    std::cout << "Random value by XorShift1024: " << xs1024_random_value << std::endl;

    // rand16
    RandomContext16 rctx_16;
    InitRandomContext16( &rctx_16 );

    next_rand16( &rctx_16 );

    double rand16_random_value = convert_to_double_rand16( &rctx_16 );
    std::cout << "Random value by rand16: " << rand16_random_value << std::endl;

    // rand32
    RandomContext32 rctx_32;
    InitRandomContext32( &rctx_32 );

    next_rand32( &rctx_32 );

    double rand32_random_value = convert_to_double_rand32( &rctx_32 );
    std::cout << "Random value by rand32: " << rand32_random_value << std::endl;

    // rand64
    InitRandomContext64( &rctx );
    next_rand64( &rctx );

    double rand64_random_value = convert_to_double_64( &rctx );
    std::cout << "Random value by rand64: " << rand64_random_value << std::endl;

    // XorShift16
    InitRandomContext16( &rctx_16 );
    next_xs16( &rctx_16 );

    double xs16_random_value = convert_to_double_xs16( &rctx_16 );
    std::cout << "Random value by XorShift16: " << xs16_random_value << std::endl;

    // XorShift32
    InitRandomContext32( &rctx_32 );
    next_xs32( &rctx_32 );

    double xs32_random_value = convert_to_double_xs32( &rctx_32 );
    std::cout << "Random value by XorShift32: " << xs32_random_value << std::endl;

    return 0;
}