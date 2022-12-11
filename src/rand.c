#include <random/rand.h>

#include <random/context.h>

// Статься про LCG:
// https://en.wikipedia.org/wiki/Linear_congruential_generator

uint16_t next_rand16( RandomContext16 *context )
{
    context->current_value = ( 34631 * context->current_value + 1 ) % RAND16_MAX;
    return context->current_value;
}

uint32_t next_rand32( RandomContext32 *context )
{
    context->current_value = ( 1103515245 * context->current_value + 12345 ) % RAND32_MAX;
    return context->current_value;
}

uint64_t next_rand64( RandomContext64 *context )
{
    context->current_value = ( 6364136223846793005ULL * context->current_value + 1442695040888963407ULL ) % RAND64_MAX;
    return context->current_value;
}