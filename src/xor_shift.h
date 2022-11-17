#ifndef __XOR_SHIFT_H__
#define __XOR_SHIFT_H__

#include <stdint.h>
#include <limits.h>
#include <time.h>

#ifndef RANDOM_MAX
    #define RANDOM_MAX UINT64_MAX
#endif

uint64_t next_xs64( uint64_t seed );
uint64_t next_xs1024( uint64_t seed );

#endif