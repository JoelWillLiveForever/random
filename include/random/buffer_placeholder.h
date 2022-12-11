#ifndef __BUFFER_PLACEHOLDER_H__
#define __BUFFER_PLACEHOLDER_H__

#include <random/export.h>

#include <random/xor_shift.h>
#include <random/rand.h>
#include <random/converter.h>

#include <stddef.h>

// XorShift16
RANDOM_EXPORT int fill_buffer_xs16( RandomContext16 *context, double *buffer, size_t size );

// XorShift32
RANDOM_EXPORT int fill_buffer_xs32( RandomContext32 *context, double *buffer, size_t size );

// XorShift64
RANDOM_EXPORT int fill_buffer_xs64( RandomContext64 *context, double *buffer, size_t size );

// XorShift1024
RANDOM_EXPORT int fill_buffer_xs1024( RandomContext1024 *context, double *buffer, size_t size );

// rand16
RANDOM_EXPORT int fill_buffer_rand16( RandomContext16 *context, double *buffer, size_t size );

// rand32
RANDOM_EXPORT int fill_buffer_rand32( RandomContext32 *context, double *buffer, size_t size );

// rand64
RANDOM_EXPORT int fill_buffer_rand64( RandomContext64 *context, double *buffer, size_t size );

// https://stackoverflow.com/questions/479207/how-to-achieve-function-overloading-in-c
// TODO: _Generic не работает
//#define fill_buffer_xorshift(RandomContext, buffer, size) _Generic(RandomContext, \
//    RandomContext16 *: fill_buffer_xs16, \
//    RandomContext32 *: fill_buffer_xs32, \
//    RandomContext64 *: fill_buffer_xs64, \
//    RandomContext1024 *: fill_buffer_xs1024 \
//)(RandomContext, buffer, size)
//
//#define fill_buffer_rand(RandomContext, buffer, size) _Generic(RandomContext, \
//    RandomContext16 *: fill_buffer_rand16, \
//    RandomContext32 *: fill_buffer_rand32, \
//    RandomContext64 *: fill_buffer_rand64 \
//)(RandomContext, buffer, size)

#endif