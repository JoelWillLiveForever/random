extern "C"
{
#include <random/xor_shift.h>
}
#include <gtest/gtest.h>

TEST( xor_shift_64, generate_number_test )
{
    RandomContext64 context = InitRandomContext64_WithSeed( 1337ULL );
    unsigned long long value = next_xs64( &context );

    EXPECT_EQ( value, 4248603512886213755ULL );
}

TEST( xor_shift_64, default_init_test )
{
    unsigned long long value = 0;

    RandomContext64 context = InitRandomContext64();
    value = next_xs64( &context );

    EXPECT_GT( value, 0 );
}

TEST( xor_shift_64, change_seed_after_default_init_test )
{
    RandomContext64 context = InitRandomContext64();

    seed_xs64( &context, 1337ULL );
    unsigned long long value = next_xs64( &context );

    EXPECT_EQ( value, 4248603512886213755ULL );
}

TEST( xor_shift_64, returned_value_and_context_value_assert_eq_test )
{
    RandomContext64 context = InitRandomContext64_WithSeed( 1337ULL );

    unsigned long long returned_value = next_xs64( &context );
    unsigned long long context_value = context.current_value;

    EXPECT_EQ( returned_value, context_value );
}

TEST( xor_shift_64, convert_to_double_test )
{
    RandomContext64 context = InitRandomContext64_WithSeed( 1337ULL );
    next_xs64( &context ); // выполнить генерацию

    double value = convert_to_float_xs64( &context );

    ASSERT_NEAR( value, 0.23, 0.01 );
}

TEST( xor_shift_64, convert_to_float_test )
{
    RandomContext64 context = InitRandomContext64_WithSeed( 1337ULL );
    next_xs64( &context ); // выполнить генерацию

    float value = convert_to_float_xs64( &context );

    ASSERT_NEAR( value, 0.23, 0.01 );
}

TEST( xor_shift_64, generate_sequence_test )
{
    RandomContext64 context = InitRandomContext64_WithSeed( 1337ULL );

    unsigned long long value1 = next_xs64( &context ),
                       value2 = next_xs64( &context ),
                       value3 = next_xs64( &context );

    EXPECT_EQ( value1, 4248603512886213755ULL );
    EXPECT_EQ( value2, 12262954633532458819ULL );
    EXPECT_EQ( value3, 6826641281920579293ULL );
}

TEST( xor_shift_1024, generate_number_test )
{
    RandomContext1024 context = InitRandomContext1024_WithSeed( 1337ULL );
    unsigned long long value = next_xs1024( &context );
    FreeRandomContext1024( &context );

    EXPECT_EQ( value, 960365845697173490ULL );
}

TEST( xor_shift_1024, default_init_test )
{
    unsigned long long value = 0;

    RandomContext1024 context = InitRandomContext1024();
    value = next_xs1024( &context );
    FreeRandomContext1024( &context );

    EXPECT_GT( value, 0 );
}

TEST( xor_shift_1024, change_seed_after_default_init_test )
{
    RandomContext1024 context = InitRandomContext1024();

    seed_xs1024( &context, 1337ULL );
    unsigned long long value = next_xs1024( &context );
    FreeRandomContext1024( &context );

    EXPECT_EQ( value, 960365845697173490ULL );
}

TEST( xor_shift_1024, returned_value_and_context_value_assert_eq_test )
{
    RandomContext1024 context = InitRandomContext1024_WithSeed( 1337ULL );

    unsigned long long returned_value = next_xs1024( &context );
    unsigned long long context_value = context.context64.current_value;

    EXPECT_EQ( returned_value, context_value );
}

TEST( xor_shift_1024, convert_to_double_test )
{
    RandomContext1024 context = InitRandomContext1024_WithSeed( 1337ULL );
    next_xs1024( &context ); // выполнить генерацию

    double value = convert_to_float_xs1024( &context );

    ASSERT_NEAR( value, 0.05, 0.01 );
}

TEST( xor_shift_1024, convert_to_float_test )
{
    RandomContext1024 context = InitRandomContext1024_WithSeed( 1337ULL );
    next_xs1024( &context ); // выполнить генерацию

    float value = convert_to_float_xs1024( &context );

    ASSERT_NEAR( value, 0.05, 0.01 );
}

TEST( xor_shift_1024, generate_sequence_test )
{
    RandomContext1024 context = InitRandomContext1024_WithSeed( 1337ULL );

    unsigned long long value1 = next_xs1024( &context ),
                       value2 = next_xs1024( &context ),
                       value3 = next_xs1024( &context );

    EXPECT_EQ( value1, 960365845697173490ULL );
    EXPECT_EQ( value2, 11511017244924075484ULL );
    EXPECT_EQ( value3, 4093647072466488439ULL );
}
