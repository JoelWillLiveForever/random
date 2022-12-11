extern "C"
{
#include <random/rand.h>
#include <random/xor_shift.h>
#include <random/buffer_placeholder.h>
}
#include <iostream>
#include <iomanip>

#define AMOUNT 100

int main( int, char ** )
{
    double *buffer_xs64 = ( double * )calloc( AMOUNT, sizeof( double ) ),
            * buffer_rand64 = ( double * )calloc( AMOUNT, sizeof( double ) );

    if ( !buffer_xs64 || !buffer_rand64 )
        return EXIT_FAILURE;

    RandomContext64 rctx;
    InitRandomContext64( &rctx );

    fill_buffer_xs64( &rctx, buffer_xs64, AMOUNT );
    fill_buffer_rand64( &rctx, buffer_rand64, AMOUNT );

    std::cout << "XorShift: \tRand: \n\n";

    for ( unsigned int i = 0; i < AMOUNT; i++ )
        std::cout << std::setw( 10 ) << buffer_xs64[i] << "\t" << buffer_rand64[i] << '\n';

    free( buffer_xs64 );
    free( buffer_rand64 );

    return EXIT_SUCCESS;
}