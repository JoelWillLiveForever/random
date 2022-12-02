#include <random/rand16.h>

#include <stdint.h>
#include <time.h>
#include <limits.h>

void InitRandomContext16( struct RandomContext16 *context )
{
    context->seed = ( uint16_t )( UINT16_MAX * ( time( NULL ) / ( double )LONG_MAX ) );
    context->current_value = context->seed;
}

void InitRandomContext16_WithSeed( struct RandomContext16 *context, uint16_t seed )
{
    context->seed = seed;
    context->current_value = context->seed;
}

void seed_rand16( struct RandomContext16 *context, uint16_t seed )
{
    context->seed = seed;
    context->current_value = seed;
}

uint16_t next_rand16( struct RandomContext16 *context )
{
    context->current_value = ( 3852 * context->current_value + 19527 ) % RANDOM16_MAX;
    return context->current_value;
}

double convert_to_double_rand16( struct RandomContext16 *context )
{
    // пофиксить с побитовыми операциями
    double value = context->current_value / ( double )RANDOM16_MAX;
    return value;
}

float convert_to_float_rand16( struct RandomContext16 *context )
{
    return ( float )convert_to_double_rand16( context );
}
