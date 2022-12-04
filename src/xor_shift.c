#include <random/xor_shift.h>

#include <stdint.h>
#include <time.h>

// XorShift64
void InitRandomContext64( RandomContext64 *context )
{
    context->seed = time( NULL );
    context->current_value = context->seed;
}

void InitRandomContext64_WithSeed( RandomContext64 *context, uint64_t seed )
{
    context->seed = seed;
    context->current_value = seed;
}

void seed_xs64( RandomContext64 *context, uint64_t seed )
{
    context->seed = seed;
    context->current_value = seed;
}

uint64_t next_xs64( RandomContext64 *context )
{
    context->current_value ^= ( context->current_value >> 12 );
    context->current_value ^= ( context->current_value << 25 );
    context->current_value ^= ( context->current_value >> 27 );

    context->current_value *= 2685821657736338717ULL;

    return context->current_value;
}

typedef union
{
    double double_value;
    uint64_t integer_value;
} DoubleInteger;

double convert_to_double_xs64( RandomContext64 *context )
{
    DoubleInteger di;
    di.integer_value = context->current_value;

    di.integer_value >>= 9;

    di.integer_value |= 0x3F80000000000000;
    di.integer_value &= 0xFFEFFFFFFFFFFFFF;

    // то же самое, но в двоичном формате
    //di.integer_value |= 0b0011111110000000000000000000000000000000000000000000000000000000U;
    //di.integer_value &= 0b1111111111101111111111111111111111111111111111111111111111111111U;

    return di.double_value;
}

// запишем float и integer в один и тот же участок памяти,
// чтобы иметь возможность работать с битами для типа float
typedef union
{
    float float_value;
    uint32_t integer_value;
} FloatInteger;

#if 0
#include <stdio.h>

void printBits( size_t const size, void const *const ptr )
{
    unsigned char *b = ( unsigned char * )ptr;
    unsigned char byte;
    int i, j;

    for ( i = size - 1; i >= 0; i-- )
    {
        for ( j = 7; j >= 0; j-- )
        {
            byte = ( b[i] >> j ) & 1;
            printf( "%u", byte );
        }
    }

    puts( "" );
}

float convert_to_float_xs64( RandomContext64 *context )
{
    // преобразовать сгенерировванное число в тип float в диапазон (0..1)
    FloatInteger fi;
    fi.integer_value = context->current_value;

    fprintf( stdout, "\nBefore: " );
    printBits( sizeof( uint32_t ), &fi.integer_value );

    fi.integer_value >>= 6;

    fprintf( stdout, "Bitwise: " );
    printBits( sizeof( uint32_t ), &fi.integer_value );

    fi.integer_value |= 0b00111100000000000000000000000000U;
    fi.integer_value &= 0b11111111011111111111111111111111U;

    fprintf( stdout, "After: " );
    printBits( sizeof( uint32_t ), &fi.integer_value );

    return fi.float_value;
}
#else
float convert_to_float_xs64( RandomContext64 *context )
{
    // Визуальный float: https://www.h-schmidt.net/FloatConverter/IEEE754.html
    // преобразовать сгенерировванное число в тип float в диапазон (0..1)

    FloatInteger fi;
    fi.integer_value = context->current_value;

    fi.integer_value >>= 6;

    fi.integer_value |= 0x3C000000;
    fi.integer_value &= 0xFF7FFFFF;

    // то же самое, но в двоичном формате
    //fi.integer_value |= 0b00111100000000000000000000000000U;
    //fi.integer_value &= 0b11111111011111111111111111111111U;

    return fi.float_value;
}
#endif

// XorShift1024
void InitRandomContext1024( RandomContext1024 *context1024 )
{
    RandomContext64 context64;
    InitRandomContext64( &context64 );

    context1024->context64 = context64;
    context1024->index = 0;

    for ( unsigned int i = 0; i < 16; i++ )
        context1024->bank[i] = next_xs64( &context1024->context64 );

    context1024->context64.current_value = context1024->context64.seed;
}

void InitRandomContext1024_WithSeed( RandomContext1024 *context1024, uint64_t seed )
{
    RandomContext64 context64;
    InitRandomContext64_WithSeed( &context64, seed );

    context1024->context64 = context64;
    context1024->index = 0;

    for ( unsigned int i = 0; i < 16; i++ )
        context1024->bank[i] = next_xs64( &context1024->context64 );

    context1024->context64.current_value = seed;
}

void seed_xs1024( RandomContext1024 *context, uint64_t seed )
{
    seed_xs64( &context->context64, seed );

    for ( unsigned int i = 0; i < 16; i++ )
        context->bank[i] = next_xs64( &context->context64 );

    context->context64.current_value = seed;
    context->index = 0;
}

uint64_t next_xs1024( RandomContext1024 *context )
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

    return ret;
}

double convert_to_double_xs1024( RandomContext1024 *context )
{
    DoubleInteger di;
    di.integer_value = context->context64.current_value;

    di.integer_value >>= 9;

    di.integer_value |= 0x3F80000000000000;
    di.integer_value &= 0xFFEFFFFFFFFFFFFF;

    // то же самое, но в двоичном формате
    //di.integer_value |= 0b0011111110000000000000000000000000000000000000000000000000000000U;
    //di.integer_value &= 0b1111111111101111111111111111111111111111111111111111111111111111U;

    return di.double_value;
}

float convert_to_float_xs1024( RandomContext1024 *context )
{
    // Визуальный float: https://www.h-schmidt.net/FloatConverter/IEEE754.html
    // преобразовать сгенерировванное число в тип float в диапазон (0..1)

    FloatInteger fi;
    fi.integer_value = context->context64.current_value;

    fi.integer_value >>= 6;

    fi.integer_value |= 0x3C000000;
    fi.integer_value &= 0xFF7FFFFF;

    // то же самое, но в двоичном формате
    //fi.integer_value |= 0b00111100000000000000000000000000U;
    //fi.integer_value &= 0b11111111011111111111111111111111U;

    return fi.float_value;
}
