#ifndef __XOR_SHIFT_THREAD_SAFE_H__
#define __XOR_SHIFT_THREAD_SAFE_H__

#include <random/export.h>

#include <stdint.h>
#include <limits.h>
#include <time.h>

#ifndef RANDOM_MAX
    #define RANDOM_MAX UINT64_MAX
#endif

RANDOM_EXPORT uint64_t next_xs64_thread_safe( uint64_t seed, uint64_t *xs64_value );
RANDOM_EXPORT uint64_t next_xs1024_thread_safe( uint64_t seed, uint64_t *xs64_value, uint64_t *xs1024_bank_numbers,
                                                uint32_t *xs1024_bank_index );

#endif