#include <random/rand16.h>

#include <stdint.h>
#include <time.h>

struct RandomContext16 InitRandomContext16()
{
    struct RandomContext16 context;
    context.seed = time( NULL );
    context.current_value = context.seed;

    return context;
}

struct RandomContext16 InitRandomContext16_WithSeed( uint16_t seed )
{
    struct RandomContext16 context;
    context.seed = seed;
    context.current_value = context.seed;

    return context;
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
    double value = context->current_value / ( double )RANDOM16_MAX;
    return value;
}

float convert_to_float_rand16( struct RandomContext16 *context )
{
    return ( float )convert_to_double_rand16( context );
}
