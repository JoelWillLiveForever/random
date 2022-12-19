#include <random/buffer_placeholder.h>

#include <random/xor_shift.h>
#include <random/rand.h>

#include <stddef.h>

typedef union
{
    double double_value;
    uint64_t integer_value;
} DoubleInteger;

int fill_buffer_xs16( RandomContext16 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    uint64_t rnd;
    DoubleInteger di;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        // первые 16 бит
        context->current_value ^= ( context->current_value >> 7 );
        context->current_value ^= ( context->current_value << 9 );
        context->current_value ^= ( context->current_value >> 8 );

        rnd = context->current_value;
        rnd <<= 16;

        // вторые 16 бит
        context->current_value ^= ( context->current_value >> 7 );
        context->current_value ^= ( context->current_value << 9 );
        context->current_value ^= ( context->current_value >> 8 );

        rnd |= context->current_value;
        rnd <<= 16;

        // третьи 16 бит
        context->current_value ^= ( context->current_value >> 7 );
        context->current_value ^= ( context->current_value << 9 );
        context->current_value ^= ( context->current_value >> 8 );

        rnd |= context->current_value;
        rnd <<= 16;

        // четвёртые 16 бит
        context->current_value ^= ( context->current_value >> 7 );
        context->current_value ^= ( context->current_value << 9 );
        context->current_value ^= ( context->current_value >> 8 );

        rnd |= context->current_value;

        // конвертация в double
        di.double_value = ( double )rnd;

        di.integer_value &= 0x3FFFFFFFFFFFFFF;
        di.integer_value |= 0x3C00000000000000;

        *start = di.double_value;
    }

    return 0;
}

int fill_buffer_xs32( RandomContext32 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    uint64_t rnd;
    DoubleInteger di;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        // первые 32 бита
        context->current_value ^= ( context->current_value >> 13 );
        context->current_value ^= ( context->current_value << 17 );
        context->current_value ^= ( context->current_value >> 5 );

        rnd = context->current_value;
        rnd <<= 32;

        // вторые 32 бита
        context->current_value ^= ( context->current_value >> 13 );
        context->current_value ^= ( context->current_value << 17 );
        context->current_value ^= ( context->current_value >> 5 );

        rnd |= context->current_value;

        // конвертация в double
        di.double_value = ( double )rnd;

        di.integer_value &= 0x3FFFFFFFFFFFFFF;
        di.integer_value |= 0x3C00000000000000;

        *start = di.double_value;
    }

    return 0;
}

int fill_buffer_xs64( RandomContext64 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    DoubleInteger di;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        context->current_value ^= ( context->current_value >> 12 );
        context->current_value ^= ( context->current_value << 25 );
        context->current_value ^= ( context->current_value >> 27 );

        context->current_value *= 2685821657736338717ULL;

        // конвертация в double
        di.double_value = ( double )context->current_value;

        di.integer_value &= 0x3FFFFFFFFFFFFFF;
        di.integer_value |= 0x3C00000000000000;

        *start = di.double_value;
    }

    return 0;
}

int fill_buffer_xs1024( RandomContext1024 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    DoubleInteger di;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        // генерация рандомного числа
        uint64_t num1 = context->bank[context->index];

        context->index++;
        context->index &= 15;

        uint64_t num2 = context->bank[context->index];

        num2 ^= ( num2 << 31 );
        num2 ^= ( num2 >> 11 );
        num1 ^= ( num1 >> 30 );

        context->bank[context->index] = num1 ^ num2;
        context->context64.current_value = context->bank[context->index] * 1181783497276652981ULL;

        // конвертация в double (явный inline)
        di.double_value = ( double )context->context64.current_value;

        di.integer_value &= 0x3FFFFFFFFFFFFFF;
        di.integer_value |= 0x3C00000000000000;

        *start = di.double_value;
    }

    return 0;
}

int fill_buffer_rand16( RandomContext16 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    uint64_t rnd;
    DoubleInteger di;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        // первые 16 бит
        context->current_value = ( 34631 * context->current_value + 1 ) % RAND16_MAX;

        rnd = context->current_value;
        rnd <<= 16;

        // вторые 16 бит
        context->current_value = ( 34631 * context->current_value + 1 ) % RAND16_MAX;

        rnd |= context->current_value;
        rnd <<= 16;

        // третьи 16 бит
        context->current_value = ( 34631 * context->current_value + 1 ) % RAND16_MAX;

        rnd |= context->current_value;
        rnd <<= 16;

        // четвёртые 16 бит
        context->current_value = ( 34631 * context->current_value + 1 ) % RAND16_MAX;

        rnd |= context->current_value;

        // конвертация в double
        di.double_value = ( double )rnd;

        di.integer_value &= 0x3FFFFFFFFFFFFFF;
        di.integer_value |= 0x3C00000000000000;

        *start = di.double_value;
    }

    return 0;
}

int fill_buffer_rand32( RandomContext32 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    uint64_t rnd;
    DoubleInteger di;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        // первые 32 бита
        context->current_value = ( 1103515245 * context->current_value + 12345 ) % RAND32_MAX;

        rnd = context->current_value;
        rnd <<= 32;

        // вторые 32 бита
        context->current_value = ( 1103515245 * context->current_value + 12345 ) % RAND32_MAX;

        rnd |= context->current_value;

        // конвертация в double
        di.double_value = ( double )rnd;

        di.integer_value &= 0x3FFFFFFFFFFFFFF;
        di.integer_value |= 0x3C00000000000000;

        *start = di.double_value;
    }

    return 0;
}

int fill_buffer_rand64( RandomContext64 *context, double *buffer, size_t size )
{
    if ( buffer == 0 || size == 0 )
        return -1;

    DoubleInteger di;

    for ( double *start = buffer, *end = buffer + size; start != end; start++ )
    {
        context->current_value = ( 6364136223846793005ULL * context->current_value + 1442695040888963407ULL ) % RAND64_MAX;

        di.double_value = ( double )context->current_value;

        di.integer_value &= 0x3FFFFFFFFFFFFFF;
        di.integer_value |= 0x3C00000000000000;

        *start = di.double_value;
    }

    return 0;
}