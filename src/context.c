#include <random/context.h>

#include <stdint.h>
#include <time.h>

// rctx 16
void InitRandomContext16( RandomContext16 *context )
{
    context->seed = ( uint16_t )time( NULL );
    context->current_value = context->seed;
}

void InitRandomContext16_WithSeed( RandomContext16 *context, uint16_t seed )
{
    context->seed = seed;
    context->current_value = context->seed;
}

// rctx 32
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

// rctx 64
void InitRandomContext64( RandomContext64 *context )
{
    context->seed = time( NULL );
    context->current_value = context->seed;
}

void InitRandomContext64_WithSeed( RandomContext64 *context, uint64_t seed )
{
    context->seed = seed;
    context->current_value = seed;
}