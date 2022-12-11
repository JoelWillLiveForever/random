#include <random/xor_shift.h>

#include <random/context.h>

uint16_t next_xs16( RandomContext16 *context )
{
    context->current_value ^= ( context->current_value >> 7 );
    context->current_value ^= ( context->current_value << 9 );
    context->current_value ^= ( context->current_value >> 8 );

    //context->current_value *= 2685821657736338717ULL;

    return context->current_value;
}

uint32_t next_xs32( RandomContext32 *context )
{
    context->current_value ^= ( context->current_value >> 13 );
    context->current_value ^= ( context->current_value << 17 );
    context->current_value ^= ( context->current_value >> 5 );

    //context->current_value *= 2685821657736338717ULL;

    return context->current_value;
}

uint64_t next_xs64( RandomContext64 *context )
{
    context->current_value ^= ( context->current_value >> 12 );
    context->current_value ^= ( context->current_value << 25 );
    context->current_value ^= ( context->current_value >> 27 );

    context->current_value *= 2685821657736338717ULL;

    return context->current_value;
}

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
    InitRandomContext64_WithSeed( &context1024->context64, seed );

    context1024->index = 0;

    for ( unsigned int i = 0; i < 16; i++ )
        context1024->bank[i] = next_xs64( &context1024->context64 );

    context1024->context64.current_value = seed;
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