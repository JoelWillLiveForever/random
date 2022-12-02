#ifndef __RAND16_H__
#define __RAND16_H__

#include <random/export.h>

#include <stdint.h>
#include <time.h>
#include <limits.h>

#ifndef RANDOM16_MAX
    #define RANDOM16_MAX UINT16_MAX
#endif

struct RandomContext16
{
    uint16_t seed;
    uint16_t current_value;
};

// Аналог функции rand()
RANDOM_EXPORT void InitRandomContext16( struct RandomContext16 *context );
RANDOM_EXPORT void InitRandomContext16_WithSeed( struct RandomContext16 *context, uint16_t seed );

RANDOM_EXPORT void seed_rand16( struct RandomContext16 *context, uint16_t seed );
RANDOM_EXPORT uint16_t next_rand16( struct RandomContext16 *context );

RANDOM_EXPORT double convert_to_double_rand16( struct RandomContext16 *context );
RANDOM_EXPORT float convert_to_float_rand16( struct RandomContext16 *context );

#endif