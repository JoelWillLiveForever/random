#ifndef __XOR_SHIFT_H__
#define __XOR_SHIFT_H__

#include <random/export.h>

#include <stdint.h>
#include <time.h>
#include <float.h>

#include <malloc.h>

#ifndef RANDOM_MAX
    #define RANDOM_MAX UINT64_MAX
#endif

typedef struct
{
    uint64_t seed;
    uint64_t current_value;
} RandomContext64;

typedef struct
{
    RandomContext64 context64;
    uint64_t bank[16];
    uint32_t index;
} RandomContext1024;

// XorShift64
RANDOM_EXPORT void InitRandomContext64( RandomContext64 *context );
RANDOM_EXPORT void InitRandomContext64_WithSeed( RandomContext64 *context, uint64_t seed );

RANDOM_EXPORT void seed_xs64( RandomContext64 *context, uint64_t seed );
RANDOM_EXPORT uint64_t next_xs64( RandomContext64 *context );

RANDOM_EXPORT double convert_to_double_xs64( RandomContext64 *context );
RANDOM_EXPORT float convert_to_float_xs64( RandomContext64 *context );

// XorShift1024
RANDOM_EXPORT void InitRandomContext1024( RandomContext1024 *context );
RANDOM_EXPORT void InitRandomContext1024_WithSeed( RandomContext1024 *context, uint64_t seed );

RANDOM_EXPORT void seed_xs1024( RandomContext1024 *context, uint64_t seed );
RANDOM_EXPORT uint64_t next_xs1024( RandomContext1024 *context );

RANDOM_EXPORT double convert_to_double_xs1024( RandomContext1024 *context );
RANDOM_EXPORT float convert_to_float_xs1024( RandomContext1024 *context );

#endif