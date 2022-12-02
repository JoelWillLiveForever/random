extern "C"
{
#include <random/rand16.h>
}
#include <iostream>

int main( int, char ** )
{
    std::cout << "rand16 max value: " << RANDOM16_MAX << '\n';

    RandomContext16 rctx;
    InitRandomContext16( &rctx );

    unsigned int counter = 100;

    while ( counter-- )
    {
        unsigned short int random = next_rand16( &rctx );
        std::cout << "Random value by rand16: " << random << std::endl;
    }

    return 0;
}