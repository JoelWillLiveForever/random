#ifndef __XOR_SHIFT_H__
#define __XOR_SHIFT_H__

#include <random/export.h>

#include <stdint.h>
#include <limits.h>
#include <time.h>

#ifndef RANDOM_MAX
    #define RANDOM_MAX UINT64_MAX
#endif

RANDOM_EXPORT uint64_t next_xs64( uint64_t seed );
RANDOM_EXPORT uint64_t next_xs1024( uint64_t seed );

#endif