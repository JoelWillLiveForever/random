#include <random/rand.h>

#include <stdint.h>
#include <time.h>

// Статься про LCG:
// https://en.wikipedia.org/wiki/Linear_congruential_generator

// rand16
void InitRandomContext16( RandomContext16 *context )
{
    context->seed = ( uint16_t ) time( NULL );
    context->current_value = context->seed;
}

void InitRandomContext16_WithSeed( RandomContext16 *context, uint16_t seed )
{
    context->seed = seed;
    context->current_value = context->seed;
}

void seed_rand16( RandomContext16 *context, uint16_t seed )
{
    context->seed = seed;
    context->current_value = seed;
}

uint16_t next_rand16( RandomContext16 *context )
{
    context->current_value = ( 75 * context->current_value + 74 ) % RANDOM16_MAX;
    return context->current_value;
}

// rand32
void InitRandomContext32( RandomContext32 *context )
{
    context->seed = ( uint32_t )time( NULL );
    context->current_value = context->seed;
}

void InitRandomContext32_WithSeed( RandomContext32 *context, uint32_t seed )
{
    context->seed = seed;
    context->current_value = context->seed;
}

void seed_rand32( RandomContext32 *context, uint32_t seed )
{
    context->seed = seed;
    context->current_value = seed;
}

uint32_t next_rand32( RandomContext32 *context )
{
    context->current_value = ( 1103515245 * context->current_value + 12345 ) % RANDOM32_MAX;
    return context->current_value;
}