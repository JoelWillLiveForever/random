#include <random/rand16.h>

#include <stdint.h>
#include <time.h>

void InitRandomContext16( RandomContext16 *context )
{
    context->seed = ( uint16_t ) time( NULL );
    context->current_value = context->seed;
}

void InitRandomContext16_WithSeed( RandomContext16 *context, uint16_t seed )
{
    context->seed = seed;
    context->current_value = context->seed;
}

void seed_rand16( RandomContext16 *context, uint16_t seed )
{
    context->seed = seed;
    context->current_value = seed;
}

uint16_t next_rand16( RandomContext16 *context )
{
    context->current_value = ( 3852 * context->current_value + 19527 ) % RANDOM16_MAX;
    return context->current_value;
}

typedef union
{
    double double_value;
    uint64_t integer_value;
} DoubleInteger;

double convert_to_double_rand16( RandomContext16 *context )
{
    DoubleInteger di;

    di.integer_value = 0;
    di.integer_value |= context->current_value; // сейчас тут только 16 бит, а нужно 64 бита

    next_rand16( context ); // сгенерируем ещё 16 бит

    di.integer_value <<= 16;    // освободим место для новых 16 бит
    di.integer_value |= context->current_value;

    next_rand16( context );

    di.integer_value <<= 16;
    di.integer_value |= context->current_value;

    next_rand16( context );

    di.integer_value <<= 16;
    di.integer_value |= context->current_value;

    di.integer_value >>= 9;

    di.integer_value |= 0x3F80000000000000;
    di.integer_value &= 0xFFEFFFFFFFFFFFFF;

    return di.double_value;
}

typedef union
{
    float float_value;
    uint32_t integer_value;
} FloatInteger;

float convert_to_float_rand16( RandomContext16 *context )
{
    FloatInteger fi;

    fi.integer_value = 0;
    fi.integer_value |= context->current_value; // сейчас тут только 16 бит, а нужно 32 бита

    next_rand16( context ); // сгенерируем ещё 16 бит

    fi.integer_value <<= 16;    // освободим место для новых 16 бит
    fi.integer_value |= context->current_value;

    fi.integer_value >>= 6;

    fi.integer_value |= 0x3C000000;
    fi.integer_value &= 0xFF7FFFFF;

    return fi.float_value;
}
