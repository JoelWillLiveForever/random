#include <random/converter.h>

#include <random/xor_shift.h>
#include <random/rand.h>

#include <stdint.h>

// Визуальный float: https://www.h-schmidt.net/FloatConverter/IEEE754.html
// Преобразовать сгенерировванное число в тип float в диапазон (0..1)

typedef union
{
    double double_value;
    uint64_t integer_value;
} DoubleInteger;

// запишем float и integer в один и тот же участок памяти,
// чтобы иметь возможность работать с битами для типа float
typedef union
{
    float float_value;
    uint32_t integer_value;
} FloatInteger;

inline double convert_to_double( uint64_t *value )
{
    DoubleInteger di;
    di.double_value = ( double ) * value;

    di.integer_value &= 0x3FFFFFFFFFFFFFF;
    di.integer_value |= 0x3C00000000000000;

    return di.double_value;
}

inline float convert_to_float( uint32_t *value )
{
    FloatInteger fi;
    fi.float_value = ( float ) * value;

    fi.integer_value &= 0b00001111111111111111111111111111U;
    fi.integer_value |= 0b00110000000000000000000000000000U;

    return fi.float_value;
}

inline double convert_to_double_xs16( RandomContext16 *context )
{
    uint64_t rnd = context->current_value; // сейчас тут только 16 бит, а нужно 64 бита

    next_xs16( context ); // сгенерируем ещё 16 бит

    rnd <<= 16;    // освободим место для новых 16 бит
    rnd |= context->current_value;

    next_xs16( context );

    rnd <<= 16;
    rnd |= context->current_value;

    next_xs16( context );

    rnd <<= 16;
    rnd |= context->current_value;

    DoubleInteger di;
    di.double_value = ( double )rnd;

    di.integer_value &= 0x3FFFFFFFFFFFFFF;
    di.integer_value |= 0x3C00000000000000;

    return di.double_value;
}

inline float convert_to_float_xs16( RandomContext16 *context )
{
    uint32_t rnd = context->current_value;

    next_xs16( context );

    rnd <<= 16;
    rnd |= context->current_value;

    FloatInteger fi;
    fi.float_value = ( float )rnd;

    fi.integer_value &= 0b00001111111111111111111111111111U;
    fi.integer_value |= 0b00110000000000000000000000000000U;

    return fi.float_value;
}

inline double convert_to_double_xs32( RandomContext32 *context )
{
    uint64_t rnd = context->current_value; // сейчас тут только 16 бит, а нужно 64 бита

    next_xs32( context ); // сгенерируем ещё 16 бит

    rnd <<= 32;    // освободим место для новых 16 бит
    rnd |= context->current_value;

    DoubleInteger di;
    di.double_value = ( double )rnd;

    di.integer_value &= 0x3FFFFFFFFFFFFFF;
    di.integer_value |= 0x3C00000000000000;

    return di.double_value;
}

inline float convert_to_float_xs32( RandomContext32 *context )
{
    FloatInteger fi;
    fi.float_value = ( float )context->current_value;

    fi.integer_value &= 0b00001111111111111111111111111111U;
    fi.integer_value |= 0b00110000000000000000000000000000U;

    return fi.float_value;
}

inline double convert_to_double_xs1024( RandomContext1024 *context )
{
    DoubleInteger di;
    di.double_value = ( double )context->context64.current_value;

    di.integer_value &= 0x3FFFFFFFFFFFFFF;
    di.integer_value |= 0x3C00000000000000;

    return di.double_value;
}

inline float convert_to_float_xs1024( RandomContext1024 *context )
{
    FloatInteger fi;
    fi.float_value = ( float )context->context64.current_value;

    // то же самое, но в двоичном формате
    fi.integer_value &= 0b00011111111111111111111111111111U;
    fi.integer_value |= 0b00100000000000000000000000000000U;

    return fi.float_value;
}

inline double convert_to_double_rand16( RandomContext16 *context )
{
    uint64_t rnd = context->current_value; // сейчас тут только 16 бит, а нужно 64 бита

    next_rand16( context ); // сгенерируем ещё 16 бит

    rnd <<= 16;    // освободим место для новых 16 бит
    rnd |= context->current_value;

    next_rand16( context );

    rnd <<= 16;
    rnd |= context->current_value;

    next_rand16( context );

    rnd <<= 16;
    rnd |= context->current_value;

    DoubleInteger di;
    di.double_value = ( double )rnd;

    di.integer_value &= 0x3FFFFFFFFFFFFFF;
    di.integer_value |= 0x3C00000000000000;

    return di.double_value;
}

inline float convert_to_float_rand16( RandomContext16 *context )
{
    uint32_t rnd = context->current_value;

    next_rand16( context );

    rnd <<= 16;
    rnd |= context->current_value;

    FloatInteger fi;
    fi.float_value = ( float )rnd;

    fi.integer_value &= 0b00001111111111111111111111111111U;
    fi.integer_value |= 0b00110000000000000000000000000000U;

    return fi.float_value;
}

inline double convert_to_double_rand32( RandomContext32 *context )
{
    uint64_t rnd = context->current_value; // сейчас тут только 16 бит, а нужно 64 бита

    next_rand32( context ); // сгенерируем ещё 16 бит

    rnd <<= 32;    // освободим место для новых 16 бит
    rnd |= context->current_value;

    DoubleInteger di;
    di.double_value = ( double )rnd;

    di.integer_value &= 0x3FFFFFFFFFFFFFF;
    di.integer_value |= 0x3C00000000000000;

    return di.double_value;
}

inline float convert_to_float_rand32( RandomContext32 *context )
{
    FloatInteger fi;
    fi.float_value = ( float )context->current_value;

    fi.integer_value &= 0b00001111111111111111111111111111U;
    fi.integer_value |= 0b00110000000000000000000000000000U;

    return fi.float_value;
}

#if 1
inline double convert_to_double_64( RandomContext64 *context )
{
    DoubleInteger di;
    di.double_value = ( double )context->current_value;

    di.integer_value &= 0x3FFFFFFFFFFFFFF;
    di.integer_value |= 0x3C00000000000000;

    // то же самое, но в двоичном формате
    //di.integer_value &= 0b0000001111111111111111111111111111111111111111111111111111111111ULL;
    //di.integer_value |= 0b0011110000000000000000000000000000000000000000000000000000000000ULL;

    return di.double_value;
}
#else
inline double convert_to_double_64( RandomContext64 *context )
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
#endif

inline float convert_to_float_64( RandomContext64 *context )
{
    FloatInteger fi;
    fi.float_value = ( float )context->current_value;

    // то же самое, но в двоичном формате
    fi.integer_value &= 0b00011111111111111111111111111111U;
    fi.integer_value |= 0b00100000000000000000000000000000U;

    return fi.float_value;
}