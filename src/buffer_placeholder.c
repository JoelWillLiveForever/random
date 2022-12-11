#include <random/buffer_placeholder.h>

#include <random/xor_shift.h>
#include <random/rand.h>
#include <random/converter.h>

#include <stddef.h>

int fill_buffer_xs16( RandomContext16 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        context->current_value ^= ( context->current_value >> 7 );
        context->current_value ^= ( context->current_value << 9 );
        context->current_value ^= ( context->current_value >> 8 );

        *start = convert_to_double_xs16( context );
    }

    return 0;
}

int fill_buffer_xs32( RandomContext32 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        context->current_value ^= ( context->current_value >> 13 );
        context->current_value ^= ( context->current_value << 17 );
        context->current_value ^= ( context->current_value >> 5 );

        *start = convert_to_double_xs32( context );
    }

    return 0;
}

int fill_buffer_xs64( RandomContext64 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        context->current_value ^= ( context->current_value >> 12 );
        context->current_value ^= ( context->current_value << 25 );
        context->current_value ^= ( context->current_value >> 27 );

        context->current_value *= 2685821657736338717ULL;

        *start = convert_to_double_64( context );
    }

    return 0;
}

int fill_buffer_xs1024( RandomContext1024 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        uint64_t num1 = context->bank[context->index];

        context->index++;
        context->index &= 15;

        uint64_t num2 = context->bank[context->index];

        num2 ^= ( num2 << 31 );
        num2 ^= ( num2 >> 11 );
        num1 ^= ( num1 >> 30 );

        context->bank[context->index] = num1 ^ num2;

        uint64_t ret = context->bank[context->index] * 1181783497276652981ULL;
        context->context64.current_value = ret;

        *start = convert_to_double_xs1024( context );
    }

    return 0;
}

int fill_buffer_rand16( RandomContext16 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        context->current_value = ( 34631 * context->current_value + 1 ) % RAND16_MAX;
        *start = convert_to_double_rand16( context );
    }

    return 0;
}

int fill_buffer_rand32( RandomContext32 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        context->current_value = ( 1103515245 * context->current_value + 12345 ) % RAND32_MAX;
        *start = convert_to_double_rand32( context );
    }

    return 0;
}

int fill_buffer_rand64( RandomContext64 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        context->current_value = ( 6364136223846793005ULL * context->current_value + 1442695040888963407ULL ) % RAND64_MAX;
        *start = convert_to_double_64( context );
    }

    return 0;
}