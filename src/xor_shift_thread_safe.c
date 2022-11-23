#include <stdint.h>
#include <limits.h>
#include <time.h>

#include <random/xor_shift_thread_safe.h>

// потоко-безопасные реализации
uint64_t xs64_gen_thread_safe( uint64_t *pointer_to_xs64_value )
{
    ( *pointer_to_xs64_value ) ^= ( ( *pointer_to_xs64_value ) >> 12 );
    ( *pointer_to_xs64_value ) ^= ( ( *pointer_to_xs64_value ) << 25 );
    ( *pointer_to_xs64_value ) ^= ( ( *pointer_to_xs64_value ) >> 27 );

    ( *pointer_to_xs64_value ) *= 2685821657736338717ULL;

    return ( *pointer_to_xs64_value );
}

uint64_t xs1024_gen_thread_safe( uint64_t *pointer_to_bank_numbers, uint32_t *pointer_to_bank_index )
{
    uint64_t num1 = pointer_to_bank_numbers[( *pointer_to_bank_index )];

    ( *pointer_to_bank_index )++;
    ( *pointer_to_bank_index ) &= 15;

    uint64_t num2 = pointer_to_bank_numbers[( *pointer_to_bank_index )];

    num2 ^= ( num2 << 31 );
    num2 ^= ( num2 >> 11 );
    num1 ^= ( num1 >> 30 );

    pointer_to_bank_numbers[( *pointer_to_bank_index )] = num1 ^ num2;

    return pointer_to_bank_numbers[( *pointer_to_bank_index )] * 1181783497276652981ULL;
}

uint64_t next_xs64_thread_safe( uint64_t seed, uint64_t *xor_shift_64_value )
{
    if ( seed )
        ( *xor_shift_64_value ) = seed;
    else if ( !( *xor_shift_64_value ) )
        ( *xor_shift_64_value ) = time( NULL );

    return xs64_gen_thread_safe( xor_shift_64_value );
}

uint64_t next_xs1024_thread_safe( uint64_t seed, uint64_t *xor_shift_64_value, uint64_t *xor_shift_1024_bank_numbers,
                                  uint32_t *xor_shift_1024_bank_index )
{
    if ( seed )
        ( *xor_shift_64_value ) = seed;
    else if ( !( *xor_shift_64_value ) )
        ( *xor_shift_64_value ) = time( NULL );

    for ( unsigned int i = 0; i < 16; i++ )
        xor_shift_1024_bank_numbers[i] = xs64_gen_thread_safe( xor_shift_64_value );

    return xs1024_gen_thread_safe( xor_shift_1024_bank_numbers, xor_shift_1024_bank_index );
}