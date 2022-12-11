extern "C"
{
#include <random/rand.h>
#include <random/xor_shift.h>
#include <random/converter.h>
}
#include <iostream>

#define AMOUNT 10

int main( int, char ** )
{
    double random;
    unsigned int counter;

    // XorShift 16
    RandomContext16 rctx16;
    InitRandomContext16( &rctx16 );

    std::cout << "[XorShift_16] Doubles:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_xs16( &rctx16 );
        random = convert_to_double_xs16( &rctx16 );

        std::cout << random << '\n';
    }

    std::cout << "\n[XorShift_16] Floats:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_xs16( &rctx16 );
        random = convert_to_float_xs16( &rctx16 );

        std::cout << random << '\n';
    }

    // XorShift 32
    RandomContext32 rctx32;
    InitRandomContext32( &rctx32 );

    std::cout << "\n\n[XorShift_32] Doubles:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_xs32( &rctx32 );
        random = convert_to_double_xs32( &rctx32 );

        std::cout << random << '\n';
    }

    std::cout << "\n[XorShift_32] Floats:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_xs32( &rctx32 );
        random = convert_to_float_xs32( &rctx32 );

        std::cout << random << '\n';
    }

    // XorShift 64
    RandomContext64 rctx64;
    InitRandomContext64( &rctx64 );

    std::cout << "\n\n[XorShift_64] Doubles:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_xs64( &rctx64 );
        random = convert_to_double_64( &rctx64 );

        std::cout << random << '\n';
    }

    std::cout << "\n[XorShift_64] Floats:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_xs64( &rctx64 );
        random = convert_to_float_64( &rctx64 );

        std::cout << random << '\n';
    }

    // XorShift 1024
    RandomContext1024 rctx1024;
    InitRandomContext1024( &rctx1024 );

    std::cout << "\n\n[XorShift_1024] Doubles:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_xs1024( &rctx1024 );
        random = convert_to_double_xs1024( &rctx1024 );

        std::cout << random << '\n';
    }

    std::cout << "\n[XorShift_1024] Floats:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_xs1024( &rctx1024 );
        random = convert_to_float_xs1024( &rctx1024 );

        std::cout << random << '\n';
    }

    // rand 16
    // reuse rctx16

    std::cout << "\n\n[rand_16] Doubles:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_rand16( &rctx16 );
        random = convert_to_double_rand16( &rctx16 );

        std::cout << random << '\n';
    }

    std::cout << "\n[rand_16] Floats:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_rand16( &rctx16 );
        random = convert_to_float_rand16( &rctx16 );

        std::cout << random << '\n';
    }

    // rand 32
    // reuse rctx32

    std::cout << "\n\n[rand_32] Doubles:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_rand32( &rctx32 );
        random = convert_to_double_rand32( &rctx32 );

        std::cout << random << '\n';
    }

    std::cout << "\n[rand_32] Floats:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_rand32( &rctx32 );
        random = convert_to_float_rand32( &rctx32 );

        std::cout << random << '\n';
    }

    // rand 64
    // reuse rctx64

    std::cout << "\n\n[rand_64] Doubles:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_rand64( &rctx64 );
        random = convert_to_double_64( &rctx64 );

        std::cout << random << '\n';
    }

    std::cout << "\n[rand_64] Floats:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        next_rand64( &rctx64 );
        random = convert_to_float_64( &rctx64 );

        std::cout << random << '\n';
    }

    // convert from number
    std::cout << "\n\n[convert_to_double] Doubles:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        uint64_t value = next_xs64( &rctx64 );
        random = convert_to_double( &value );

        std::cout << random << '\n';
    }

    std::cout << "\n[convert_to_float] Floats:\n";
    counter = 0;

    while ( counter++ < AMOUNT )
    {
        uint32_t value = ( uint32_t )next_xs64( &rctx64 );
        random = convert_to_float( &value );

        std::cout << random << '\n';
    }

    return 0;
}