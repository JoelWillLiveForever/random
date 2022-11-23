#include <stdint.h>
#include <limits.h>
#include <time.h>

#include <random/xor_shift.h>

uint64_t current_xs64_value;
uint64_t xs64_gen( void )
{
    current_xs64_value ^= ( current_xs64_value >> 12 );
    current_xs64_value ^= ( current_xs64_value << 25 );
    current_xs64_value ^= ( current_xs64_value >> 27 );

    current_xs64_value *= 2685821657736338717ULL;

    return current_xs64_value;
}

uint64_t bank_numbers[16];
uint32_t bank_index = 0;
uint64_t xs1024_gen( void )
{
    uint64_t num1 = bank_numbers[bank_index];

    bank_index++;
    bank_index &= 15;

    uint64_t num2 = bank_numbers[bank_index];

    num2 ^= ( num2 << 31 );
    num2 ^= ( num2 >> 11 );
    num1 ^= ( num1 >> 30 );

    bank_numbers[bank_index] = num1 ^ num2;

    return bank_numbers[bank_index] * 1181783497276652981ULL;
}

uint64_t next_xs64( uint64_t seed )
{
    if ( seed )
        current_xs64_value = seed;
    else if ( !current_xs64_value )
        current_xs64_value = time( NULL );

    return xs64_gen();
}

uint64_t next_xs1024( uint64_t seed )
{
    if ( seed )
        current_xs64_value = seed;
    else if ( !current_xs64_value )
        current_xs64_value = time( NULL );

    for ( unsigned int i = 0; i < 16; i++ )
        bank_numbers[i] = xs64_gen();

    return xs1024_gen();
}
