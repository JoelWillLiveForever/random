#ifndef __RAND16_H__
#define __RAND16_H__

#include <random/export.h>

#include <stdint.h>
#include <time.h>

#ifndef RANDOM16_MAX
    #define RANDOM16_MAX UINT16_MAX
#endif

#ifndef RANDOM32_MAX
    #define RANDOM32_MAX (1U + INT32_MAX)
#endif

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

// Аналог функции rand() на 16 бит
RANDOM_EXPORT void InitRandomContext16( RandomContext16 *context );
RANDOM_EXPORT void InitRandomContext16_WithSeed( RandomContext16 *context, uint16_t seed );

RANDOM_EXPORT void seed_rand16( RandomContext16 *context, uint16_t seed );
RANDOM_EXPORT uint16_t next_rand16( RandomContext16 *context );

// Аналог функции rand() на 32 бит
RANDOM_EXPORT void InitRandomContext32( RandomContext32 *context );
RANDOM_EXPORT void InitRandomContext32_WithSeed( RandomContext32 *context, uint32_t seed );

RANDOM_EXPORT void seed_rand32( RandomContext32 *context, uint32_t seed );
RANDOM_EXPORT uint32_t next_rand32( RandomContext32 *context );

#endif