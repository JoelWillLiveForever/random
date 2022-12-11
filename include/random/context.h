#ifndef __CONTEXT_H__
#define __CONTEXT_H__

#include <random/export.h>

#include <stdint.h>
#include <time.h>

typedef struct
{
    uint16_t seed;
    uint16_t current_value;
} RandomContext16;

typedef struct
{
    uint32_t seed;
    uint32_t current_value;
} RandomContext32;

typedef struct
{
    uint64_t seed;
    uint64_t current_value;
} RandomContext64;

// rctx 16
RANDOM_EXPORT void InitRandomContext16( RandomContext16 *context );
RANDOM_EXPORT void InitRandomContext16_WithSeed( RandomContext16 *context, uint16_t seed );

// rctx 32
RANDOM_EXPORT void InitRandomContext32( RandomContext32 *context );
RANDOM_EXPORT void InitRandomContext32_WithSeed( RandomContext32 *context, uint32_t seed );

// rctx 64
RANDOM_EXPORT void InitRandomContext64( RandomContext64 *context );
RANDOM_EXPORT void InitRandomContext64_WithSeed( RandomContext64 *context, uint64_t seed );

#endif