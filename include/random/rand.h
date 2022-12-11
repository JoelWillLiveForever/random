#ifndef __RAND16_H__
#define __RAND16_H__

#include <random/export.h>

#include <random/context.h>

#ifndef RAND16_MAX
    #define RAND16_MAX UINT16_MAX
#endif

#ifndef RAND32_MAX
    #define RAND32_MAX (1U + INT32_MAX)
#endif

#ifndef RAND64_MAX
    #define RAND64_MAX UINT64_MAX
#endif

// Аналог функции rand() на 16 бит
RANDOM_EXPORT uint16_t next_rand16( RandomContext16 *context );

// Аналог функции rand() на 32 бит
RANDOM_EXPORT uint32_t next_rand32( RandomContext32 *context );

// Аналог функции rand() на 64 бит
RANDOM_EXPORT uint64_t next_rand64( RandomContext64 *context );

#endif