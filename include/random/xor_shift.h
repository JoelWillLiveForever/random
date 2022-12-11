#ifndef __XOR_SHIFT_H__
#define __XOR_SHIFT_H__

#include <random/export.h>

#include <random/context.h>

#ifndef XS16_MAX
    #define XS16_MAX UINT16_MAX
#endif

#ifndef XS32_MAX
    #define XS32_MAX UINT32_MAX
#endif

#ifndef XS64_MAX
    #define XS64_MAX UINT64_MAX
#endif

#ifndef XS1024_MAX
    #define XS1024_MAX XS64_MAX
#endif

// Контекст для XorShift1024 объявлен здесь, чтобы не тянуть его в модуль общих контекстов context.h
typedef struct
{
    RandomContext64 context64;
    uint64_t bank[16];
    uint32_t index;
} RandomContext1024;

// XorShift16
RANDOM_EXPORT uint16_t next_xs16( RandomContext16 *context );

// XorShift32
RANDOM_EXPORT uint32_t next_xs32( RandomContext32 *context );

// XorShift64
RANDOM_EXPORT uint64_t next_xs64( RandomContext64 *context );

// XorShift1024 (использует XorShift64 для инициализации)
RANDOM_EXPORT void InitRandomContext1024( RandomContext1024 *context );
RANDOM_EXPORT void InitRandomContext1024_WithSeed( RandomContext1024 *context, uint64_t seed );

RANDOM_EXPORT uint64_t next_xs1024( RandomContext1024 *context );

#endif