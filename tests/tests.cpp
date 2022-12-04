extern "C"
{
#include <random/xor_shift.h>
#include <random/rand16.h>
}
#include <gtest/gtest.h>

TEST( xor_shift_64, generate_number_test )
{
    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 1337ULL );

    unsigned long long value = next_xs64( &context );

    EXPECT_EQ( value, 4248603512886213755ULL );
}

TEST( xor_shift_64, default_init_test )
{
    unsigned long long value = 0;

    RandomContext64 context;
    InitRandomContext64( &context );

    value = next_xs64( &context );

    EXPECT_GT( value, 0 );
}

TEST( xor_shift_64, change_seed_after_default_init_test )
{
    RandomContext64 context;
    InitRandomContext64( &context );

    seed_xs64( &context, 1337ULL );
    unsigned long long value = next_xs64( &context );

    EXPECT_EQ( value, 4248603512886213755ULL );
}

TEST( xor_shift_64, returned_value_and_context_value_assert_eq_test )
{
    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 1337ULL );

    unsigned long long returned_value = next_xs64( &context );
    unsigned long long context_value = context.current_value;

    EXPECT_EQ( returned_value, context_value );
}

TEST( xor_shift_64, convert_to_double_test )
{
    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 1337ULL );

    next_xs64( &context ); // выполнить генерацию

    double value = convert_to_float_xs64( &context );

    ASSERT_NEAR( value, 0.16, 0.01 );
}

TEST( xor_shift_64, convert_to_float_test )
{
    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 1337ULL );

    next_xs64( &context ); // выполнить генерацию

    float value = convert_to_float_xs64( &context );

    ASSERT_NEAR( value, 0.16, 0.01 );
}

TEST( xor_shift_64, generate_sequence_test )
{
    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 0303ULL );

    unsigned long long value1 = next_xs64( &context ),
                       value2 = next_xs64( &context ),
                       value3 = next_xs64( &context );

    EXPECT_EQ( value1, 13864048640308667015ULL );
    EXPECT_EQ( value2, 4660998655316946880ULL );
    EXPECT_EQ( value3, 12156090407269133075ULL );
}

TEST( xor_shift_1024, generate_number_test )
{
    RandomContext1024 context;
    InitRandomContext1024_WithSeed( &context, 1337ULL );

    unsigned long long value = next_xs1024( &context );

    EXPECT_EQ( value, 960365845697173490ULL );
}

TEST( xor_shift_1024, default_init_test )
{
    unsigned long long value = 0;

    RandomContext1024 context;
    InitRandomContext1024( &context );

    value = next_xs1024( &context );

    EXPECT_GT( value, 0 );
}

TEST( xor_shift_1024, change_seed_after_default_init_test )
{
    RandomContext1024 context;
    InitRandomContext1024( &context );

    seed_xs1024( &context, 1337ULL );
    unsigned long long value = next_xs1024( &context );

    EXPECT_EQ( value, 960365845697173490ULL );
}

TEST( xor_shift_1024, returned_value_and_context_value_assert_eq_test )
{
    RandomContext1024 context;
    InitRandomContext1024_WithSeed( &context, 1337ULL );

    unsigned long long returned_value = next_xs1024( &context );
    unsigned long long context_value = context.context64.current_value;

    EXPECT_EQ( returned_value, context_value );
}

TEST( xor_shift_1024, convert_to_double_test )
{
    RandomContext1024 context;
    InitRandomContext1024_WithSeed( &context, 1337ULL );

    next_xs1024( &context ); // выполнить генерацию

    double value = convert_to_float_xs1024( &context );

    ASSERT_NEAR( value, 0.98, 0.01 );
}

TEST( xor_shift_1024, convert_to_float_test )
{
    RandomContext1024 context;
    InitRandomContext1024_WithSeed( &context, 1337ULL );

    next_xs1024( &context ); // выполнить генерацию

    float value = convert_to_float_xs1024( &context );

    ASSERT_NEAR( value, 0.98, 0.01 );
}

TEST( xor_shift_1024, generate_sequence_test )
{
    RandomContext1024 context;
    InitRandomContext1024_WithSeed( &context, 3112ULL );

    unsigned long long value1 = next_xs1024( &context ),
                       value2 = next_xs1024( &context ),
                       value3 = next_xs1024( &context );

    EXPECT_EQ( value1, 2900618178704604021ULL );
    EXPECT_EQ( value2, 15276830737849034876ULL );
    EXPECT_EQ( value3, 15355750853850582283ULL );
}

// rand16
TEST( rand16, generate_number_test )
{
    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 1337 );

    unsigned short int value = next_rand16( &context );

    EXPECT_EQ( value, 57921 );
}

TEST( rand16, default_init_test )
{
    unsigned short int value = 0;

    RandomContext16 context;
    InitRandomContext16( &context );

    value = next_rand16( &context );

    EXPECT_GT( value, 0 );
}

TEST( rand16, change_seed_after_default_init_test )
{
    RandomContext16 context;
    InitRandomContext16( &context );

    seed_rand16( &context, 1337 );
    unsigned short int value = next_rand16( &context );

    EXPECT_EQ( value, 57921 );
}

TEST( rand16, returned_value_and_context_value_assert_eq_test )
{
    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 1337 );

    unsigned short int returned_value = next_rand16( &context );
    unsigned short int context_value = context.current_value;

    EXPECT_EQ( returned_value, context_value );
}

TEST( rand16, convert_to_double_test )
{
    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 1337 );

    next_rand16( &context ); // выполнить генерацию

    double value = convert_to_float_rand16( &context );

    ASSERT_NEAR( value, 0.53, 0.01 );
}

TEST( rand16, convert_to_float_test )
{
    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 1337 );

    next_rand16( &context ); // выполнить генерацию

    float value = convert_to_float_rand16( &context );

    ASSERT_NEAR( value, 0.53, 0.01 );
}

TEST( rand16, generate_sequence_test )
{
    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 2302 );

    unsigned long long value1 = next_rand16( &context ),
                       value2 = next_rand16( &context ),
                       value3 = next_rand16( &context );

    EXPECT_EQ( value1, 39606 );
    EXPECT_EQ( value2, 16359 );
    EXPECT_EQ( value3, 55260 );
}