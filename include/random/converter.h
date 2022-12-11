#ifndef __CONVERTER_H__
#define __CONVERTER_H__

#include <random/export.h>

#include <random/xor_shift.h>
#include <random/rand.h>

#include <stdint.h>

// convert from value
RANDOM_EXPORT inline double convert_to_double( uint64_t *value );
RANDOM_EXPORT inline float convert_to_float( uint32_t *value );

// convert from random context
RANDOM_EXPORT inline double convert_to_double_xs16( RandomContext16 *context );
RANDOM_EXPORT inline float convert_to_float_xs16( RandomContext16 *context );

RANDOM_EXPORT inline double convert_to_double_xs32( RandomContext32 *context );
RANDOM_EXPORT inline float convert_to_float_xs32( RandomContext32 *context );

RANDOM_EXPORT inline double convert_to_double_xs1024( RandomContext1024 *context );
RANDOM_EXPORT inline float convert_to_float_xs1024( RandomContext1024 *context );

RANDOM_EXPORT inline double convert_to_double_rand16( RandomContext16 *context );
RANDOM_EXPORT inline float convert_to_float_rand16( RandomContext16 *context );

RANDOM_EXPORT inline double convert_to_double_rand32( RandomContext32 *context );
RANDOM_EXPORT inline float convert_to_float_rand32( RandomContext32 *context );

// общая функция для rand_64 и XorShift64
RANDOM_EXPORT inline double convert_to_double_64( RandomContext64 *context );
RANDOM_EXPORT inline float convert_to_float_64( RandomContext64 *context );

#endif