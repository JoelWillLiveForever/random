#include <stdint.h>
#include <limits.h>
#include <time.h>

#include <malloc.h>

#include <stdio.h>

#include <random/xor_shift.h>

// XorShift64
struct RandomContext64 InitRandomContext64()
{
    struct RandomContext64 context;

    context.seed = time( NULL );
    context.current_value = context.seed;

    return context;
}

struct RandomContext64 InitRandomContext64_WithSeed( uint64_t seed )
{
    struct RandomContext64 context;

    context.seed = seed;
    context.current_value = seed;

    return context;
}

void seed_xs64( struct RandomContext64 *context, uint64_t seed )
{
    context->seed = seed;
    context->current_value = seed;
}

uint64_t next_xs64( struct RandomContext64 *context )
{
    context->current_value ^= ( context->current_value >> 12 );
    context->current_value ^= ( context->current_value << 25 );
    context->current_value ^= ( context->current_value >> 27 );

    context->current_value *= 2685821657736338717ULL;

    return context->current_value;
}

double convert_to_double_xs64( struct RandomContext64 *context )
{
    double value = ( context->current_value / ( double )RANDOM_MAX );
    return value;
}

float convert_to_float_xs64( struct RandomContext64 *context )
{
    return ( float )convert_to_double_xs64( context );
}

// XorShift1024
struct RandomContext1024 InitRandomContext1024()
{
    struct RandomContext64 context64;
    context64.seed = time( NULL );
    context64.current_value = context64.seed;

    struct RandomContext1024 context1024;
    context1024.context64 = context64;
    context1024.bank = ( uint64_t * )calloc( 16, sizeof( uint64_t ) );
    context1024.index = 0;

    for ( unsigned int i = 0; i < 16; i++ )
        context1024.bank[i] = next_xs64( &context1024.context64 );

    context1024.context64.current_value = context1024.context64.seed;

    return context1024;
}

struct RandomContext1024 InitRandomContext1024_WithSeed( uint64_t seed )
{
    struct RandomContext64 context64;
    context64.seed = seed;
    context64.current_value = seed;

    struct RandomContext1024 context1024;
    context1024.context64 = context64;
    context1024.bank = ( uint64_t * )calloc( 16, sizeof( uint64_t ) );
    context1024.index = 0;

    for ( unsigned int i = 0; i < 16; i++ )
        context1024.bank[i] = next_xs64( &context1024.context64 );

    context1024.context64.current_value = seed;

    return context1024;
}

void FreeRandomContext1024( struct RandomContext1024 *context )
{
    free( context->bank );
}

void seed_xs1024( struct RandomContext1024 *context, uint64_t seed )
{
    seed_xs64( &context->context64, seed );

    for ( unsigned int i = 0; i < 16; i++ )
        context->bank[i] = next_xs64( &context->context64 );

    context->context64.current_value = seed;
    context->index = 0;
}

uint64_t next_xs1024( struct RandomContext1024 *context )
{
    uint64_t num1 = context->bank[context->index];

    context->index++;
    context->index &= 15;

    uint64_t num2 = context->bank[context->index];

    num2 ^= ( num2 << 31 );
    num2 ^= ( num2 >> 11 );
    num1 ^= ( num1 >> 30 );

    context->bank[context->index] = num1 ^ num2;

    uint64_t ret = context->bank[context->index] * 1181783497276652981ULL;
    context->context64.current_value = ret;

    return ret;
}

double convert_to_double_xs1024( struct RandomContext1024 *context )
{
    double value = context->context64.current_value / ( double )RANDOM_MAX;
    return value;
}

float convert_to_float_xs1024( struct RandomContext1024 *context )
{
    return ( float )convert_to_double_xs1024( context );
}
