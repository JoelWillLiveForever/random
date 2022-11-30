#ifndef __XOR_SHIFT_H__
#define __XOR_SHIFT_H__

#include <random/export.h>

#include <stdint.h>
#include <limits.h>
#include <time.h>

#include <malloc.h>

#ifndef RANDOM_MAX
    #define RANDOM_MAX UINT64_MAX
#endif

RANDOM_EXPORT struct RandomContext64
{
    uint64_t seed;
    uint64_t current_value;
};

RANDOM_EXPORT struct RandomContext1024
{
    struct RandomContext64 context64;
    uint64_t *bank;
    uint32_t index;
};

// XorShift64
RANDOM_EXPORT struct RandomContext64 InitRandomContext64();
RANDOM_EXPORT struct RandomContext64 InitRandomContext64_WithSeed( uint64_t seed );

//RANDOM_EXPORT void FreeRandomContext64(struct RandomContext64 *context);

RANDOM_EXPORT void seed_xs64( struct RandomContext64 *context, uint64_t seed );
RANDOM_EXPORT uint64_t next_xs64( struct RandomContext64 *context );

RANDOM_EXPORT uint64_t next_xs64( struct RandomContext64 *context );

RANDOM_EXPORT double convert_to_double_xs64( struct RandomContext64 *context );
RANDOM_EXPORT float convert_to_float_xs64( struct RandomContext64 *context );

// XorShift1024
RANDOM_EXPORT struct RandomContext1024 InitRandomContext1024();
RANDOM_EXPORT struct RandomContext1024 InitRandomContext1024_WithSeed( uint64_t seed );

RANDOM_EXPORT void FreeRandomContext1024( struct RandomContext1024 *context );

RANDOM_EXPORT void seed_xs1024( struct RandomContext1024 *context, uint64_t seed );
RANDOM_EXPORT uint64_t next_xs1024( struct RandomContext1024 *context );

RANDOM_EXPORT double convert_to_double_xs1024( struct RandomContext1024 *context );
RANDOM_EXPORT float convert_to_float_xs1024( struct RandomContext1024 *context );

#endif