extern "C"
{
#include <random/xor_shift.h>
#include <random/rand.h>
#include <random/converter.h>
#include <random/buffer_placeholder.h>
}

#include <gtest/gtest.h>
#include <gmock/gmock.h>

#include <iostream>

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

    InitRandomContext64_WithSeed( &context, 1337ULL );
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

    double value = convert_to_double_64( &context );

    ASSERT_NEAR( value, 0.23, 0.01 );
}

TEST( xor_shift_64, convert_to_float_test )
{
    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 1337ULL );

    next_xs64( &context ); // выполнить генерацию

    float value = convert_to_float_64( &context );

    ASSERT_NEAR( value, 0.23, 0.01 );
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

    InitRandomContext1024_WithSeed( &context, 1337ULL );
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

    double value = convert_to_double_xs1024( &context );

    ASSERT_NEAR( value, 0.05, 0.01 );
}

TEST( xor_shift_1024, convert_to_float_test )
{
    RandomContext1024 context;
    InitRandomContext1024_WithSeed( &context, 1337ULL );

    next_xs1024( &context ); // выполнить генерацию

    float value = convert_to_float_xs1024( &context );

    ASSERT_NEAR( value, 0.05, 0.01 );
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

    EXPECT_EQ( value, 33938 );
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

    InitRandomContext16_WithSeed( &context, 1337 );
    unsigned short int value = next_rand16( &context );

    EXPECT_EQ( value, 33938 );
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

    double value = convert_to_double_rand16( &context );

    ASSERT_NEAR( value, 0.51, 0.01 );
}

TEST( rand16, convert_to_float_test )
{
    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 1337 );

    next_rand16( &context ); // выполнить генерацию

    float value = convert_to_float_rand16( &context );

    ASSERT_NEAR( value, 0.51, 0.01 );
}

TEST( rand16, generate_sequence_test )
{
    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 2302 );

    unsigned short int value1 = next_rand16( &context ),
                       value2 = next_rand16( &context ),
                       value3 = next_rand16( &context );

    EXPECT_EQ( value1, 30003 );
    EXPECT_EQ( value2, 42004 );
    EXPECT_EQ( value3, 25665 );
}

// rand32
TEST( rand32, generate_number_test )
{
    RandomContext32 context;
    InitRandomContext32_WithSeed( &context, 1337 );

    unsigned int value = next_rand32( &context );

    EXPECT_EQ( value, 78628734 );
}

TEST( rand32, default_init_test )
{
    unsigned int value = 0;

    RandomContext32 context;
    InitRandomContext32( &context );

    value = next_rand32( &context );

    EXPECT_GT( value, 0 );
}

TEST( rand32, change_seed_after_default_init_test )
{
    RandomContext32 context;
    InitRandomContext32( &context );

    InitRandomContext32_WithSeed( &context, 1337 );
    unsigned int value = next_rand32( &context );

    EXPECT_EQ( value, 78628734 );
}

TEST( rand32, returned_value_and_context_value_assert_eq_test )
{
    RandomContext32 context;
    InitRandomContext32_WithSeed( &context, 1337 );

    unsigned int returned_value = next_rand32( &context );
    unsigned int context_value = context.current_value;

    EXPECT_EQ( returned_value, context_value );
}

TEST( rand32, convert_to_double_test )
{
    RandomContext32 context;
    InitRandomContext32_WithSeed( &context, 1337 );

    next_rand32( &context ); // выполнить генерацию

    double value = convert_to_double_rand32( &context );

    ASSERT_NEAR( value, 0.018, 0.001 );
}

TEST( rand32, convert_to_float_test )
{
    RandomContext32 context;
    InitRandomContext32_WithSeed( &context, 1337 );

    next_rand32( &context ); // выполнить генерацию

    float value = convert_to_float_rand32( &context );

    ASSERT_NEAR( value, 0.018, 0.001 );
}

TEST( rand32, generate_sequence_test )
{
    RandomContext32 context;
    InitRandomContext32_WithSeed( &context, 2302 );

    unsigned int value1 = next_rand32( &context ),
                 value2 = next_rand32( &context ),
                 value3 = next_rand32( &context );

    EXPECT_EQ( value1, 1966434399 );
    EXPECT_EQ( value2, 100962988 );
    EXPECT_EQ( value3, 296422261 );
}

// xor shift 16
TEST( xor_shift_16, generate_number_test )
{
    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 1337 );

    unsigned short int value = next_xs16( &context );

    EXPECT_EQ( value, 25424 );
}

TEST( xor_shift_16, default_init_test )
{
    unsigned short int value = 0;

    RandomContext16 context;
    InitRandomContext16( &context );

    value = next_xs16( &context );

    EXPECT_GT( value, 0 );
}

TEST( xor_shift_16, change_seed_after_default_init_test )
{
    RandomContext16 context;
    InitRandomContext16( &context );

    InitRandomContext16_WithSeed( &context, 1337 );
    unsigned short int value = next_xs16( &context );

    EXPECT_EQ( value, 25424 );
}

TEST( xor_shift_16, returned_value_and_context_value_assert_eq_test )
{
    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 1337 );

    unsigned short int returned_value = next_xs16( &context );
    unsigned short int context_value = context.current_value;

    EXPECT_EQ( returned_value, context_value );
}

TEST( xor_shift_16, convert_to_double_test )
{
    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 1337 );

    next_xs16( &context ); // выполнить генерацию

    double value = convert_to_double_xs16( &context );

    ASSERT_NEAR( value, 0.38, 0.01 );
}

TEST( xor_shift_16, convert_to_float_test )
{
    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 1337 );

    next_xs16( &context ); // выполнить генерацию

    float value = convert_to_float_xs16( &context );

    ASSERT_NEAR( value, 0.38, 0.01 );
}

TEST( xor_shift_16, generate_sequence_test )
{
    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 0303 );

    unsigned short int value1 = next_xs16( &context ),
                       value2 = next_xs16( &context ),
                       value3 = next_xs16( &context );

    EXPECT_EQ( value1, 33862 );
    EXPECT_EQ( value2, 6487 );
    EXPECT_EQ( value3, 54198 );
}

// xor shift 32
TEST( xor_shift_32, generate_number_test )
{
    RandomContext32 context;
    InitRandomContext32_WithSeed( &context, 1337 );

    unsigned int value = next_xs32( &context );

    EXPECT_EQ( value, 169973008 );
}

TEST( xor_shift_32, default_init_test )
{
    unsigned int value = 0;

    RandomContext32 context;
    InitRandomContext32( &context );

    value = next_xs32( &context );

    EXPECT_GT( value, 0 );
}

TEST( xor_shift_32, change_seed_after_default_init_test )
{
    RandomContext32 context;
    InitRandomContext32( &context );

    InitRandomContext32_WithSeed( &context, 1337ULL );
    unsigned int value = next_xs32( &context );

    EXPECT_EQ( value, 169973008 );
}

TEST( xor_shift_32, returned_value_and_context_value_assert_eq_test )
{
    RandomContext32 context;
    InitRandomContext32_WithSeed( &context, 1337 );

    unsigned int returned_value = next_xs32( &context );
    unsigned int context_value = context.current_value;

    EXPECT_EQ( returned_value, context_value );
}

TEST( xor_shift_32, convert_to_double_test )
{
    RandomContext32 context;
    InitRandomContext32_WithSeed( &context, 1337 );

    next_xs32( &context ); // выполнить генерацию

    double value = convert_to_double_xs32( &context );

    ASSERT_NEAR( value, 0.03, 0.01 );
}

TEST( xor_shift_32, convert_to_float_test )
{
    RandomContext32 context;
    InitRandomContext32_WithSeed( &context, 1337 );

    next_xs32( &context ); // выполнить генерацию

    float value = convert_to_float_xs32( &context );

    ASSERT_NEAR( value, 0.03, 0.01 );
}

TEST( xor_shift_32, generate_sequence_test )
{
    RandomContext32 context;
    InitRandomContext32_WithSeed( &context, 0303 );

    unsigned int value1 = next_xs32( &context ),
                 value2 = next_xs32( &context ),
                 value3 = next_xs32( &context );

    EXPECT_EQ( value1, 25833669 );
    EXPECT_EQ( value2, 2070359408 );
    EXPECT_EQ( value3, 2471051771 );
}

// rand64
TEST( rand64, generate_number_test )
{
    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 1337ULL );

    unsigned long long value = next_rand64( &context );

    EXPECT_EQ( value, 6343808343947916116ULL );
}

TEST( rand64, default_init_test )
{
    unsigned long long value = 0;

    RandomContext64 context;
    InitRandomContext64( &context );

    value = next_rand64( &context );

    EXPECT_GT( value, 0 );
}

TEST( rand64, change_seed_after_default_init_test )
{
    RandomContext64 context;
    InitRandomContext64( &context );

    InitRandomContext64_WithSeed( &context, 1337ULL );
    unsigned long long value = next_rand64( &context );

    EXPECT_EQ( value, 6343808343947916116ULL );
}

TEST( rand64, returned_value_and_context_value_assert_eq_test )
{
    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 1337ULL );

    unsigned long long returned_value = next_rand64( &context );
    unsigned long long context_value = context.current_value;

    EXPECT_EQ( returned_value, context_value );
}

TEST( rand64, convert_to_double_test )
{
    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 1337ULL );

    next_rand64( &context ); // выполнить генерацию

    double value = convert_to_double_64( &context );

    ASSERT_NEAR( value, 0.34, 0.01 );
}

TEST( rand64, convert_to_float_test )
{
    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 1337ULL );

    next_rand64( &context ); // выполнить генерацию

    float value = convert_to_float_64( &context );

    ASSERT_NEAR( value, 0.34, 0.01 );
}

TEST( rand64, generate_sequence_test )
{
    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 0303ULL );

    unsigned long long value1 = next_rand64( &context ),
                       value2 = next_rand64( &context ),
                       value3 = next_rand64( &context );

    EXPECT_EQ( value1, 6517405752473641110ULL );
    EXPECT_EQ( value2, 11158285421269214637ULL );
    EXPECT_EQ( value3, 18397993637796426680ULL );
}

//TEST(buffer_placeholder, xorshift_generic_func_test)
//{
//    RandomContext64 context;
//    InitRandomContext64_WithSeed(&context, 1337ULL);
//
//    int size = 10;
//    double* buffer = (double*)calloc(size, sizeof(double));
//
//    int ret = fill_buffer_xorshift(&context, buffer, size);
//
//    EXPECT_EQ(ret, 0);
//}

TEST( buffer_placeholder, fill_buffer_xs16_test )
{
    const double expected[] = { 0.38, 0.33, 0.27 };

    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 1337ULL );

    int size = 3;
    double *buffer = ( double * )calloc( size, sizeof( double ) );

    int ret = fill_buffer_xs16( &context, buffer, size );

    EXPECT_EQ( ret, 0 );
    ASSERT_THAT( std::vector<double>( buffer, buffer + size ), ::testing::Pointwise( ::testing::DoubleNear( 0.01 ),
                                                                                     expected ) );

    free( buffer );
}

TEST( buffer_placeholder, fill_buffer_xs32_test )
{
    const double expected[] = { 0.03, 0.95, 0.35 };

    RandomContext32 context;
    InitRandomContext32_WithSeed( &context, 1337ULL );

    int size = 3;
    double *buffer = ( double * )calloc( size, sizeof( double ) );

    int ret = fill_buffer_xs32( &context, buffer, size );

    EXPECT_EQ( ret, 0 );
    ASSERT_THAT( std::vector<double>( buffer, buffer + size ), ::testing::Pointwise( ::testing::DoubleNear( 0.01 ),
                                                                                     expected ) );

    free( buffer );
}

TEST( buffer_placeholder, fill_buffer_xs64_test )
{
    const double expected[] = { 0.23, 0.66, 0.37 };

    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 1337ULL );

    int size = 3;
    double *buffer = ( double * )calloc( size, sizeof( double ) );

    int ret = fill_buffer_xs64( &context, buffer, size );

    EXPECT_EQ( ret, 0 );
    ASSERT_THAT( std::vector<double>( buffer, buffer + size ), ::testing::Pointwise( ::testing::DoubleNear( 0.01 ),
                                                                                     expected ) );

    free( buffer );
}

TEST( buffer_placeholder, fill_buffer_xs1024_test )
{
    const double expected[] = { 0.05, 0.62, 0.22 };

    RandomContext1024 context;
    InitRandomContext1024_WithSeed( &context, 1337ULL );

    int size = 3;
    double *buffer = ( double * )calloc( size, sizeof( double ) );

    int ret = fill_buffer_xs1024( &context, buffer, size );

    EXPECT_EQ( ret, 0 );
    ASSERT_THAT( std::vector<double>( buffer, buffer + size ), ::testing::Pointwise( ::testing::DoubleNear( 0.01 ),
                                                                                     expected ) );

    free( buffer );
}

TEST( buffer_placeholder, fill_buffer_rand16_test )
{
    const double expected[] = { 0.51, 0.33, 0.31 };

    RandomContext16 context;
    InitRandomContext16_WithSeed( &context, 1337ULL );

    int size = 3;
    double *buffer = ( double * )calloc( size, sizeof( double ) );

    int ret = fill_buffer_rand16( &context, buffer, size );

    EXPECT_EQ( ret, 0 );
    ASSERT_THAT( std::vector<double>( buffer, buffer + size ), ::testing::Pointwise( ::testing::DoubleNear( 0.01 ),
                                                                                     expected ) );

    free( buffer );
}

TEST( buffer_placeholder, fill_buffer_rand32_test )
{
    const double expected[] = { 0.01, 0.21, 0.16 };

    RandomContext32 context;
    InitRandomContext32_WithSeed( &context, 1337ULL );

    int size = 3;
    double *buffer = ( double * )calloc( size, sizeof( double ) );

    int ret = fill_buffer_rand32( &context, buffer, size );

    EXPECT_EQ( ret, 0 );
    ASSERT_THAT( std::vector<double>( buffer, buffer + size ), ::testing::Pointwise( ::testing::DoubleNear( 0.01 ),
                                                                                     expected ) );

    free( buffer );
}

TEST( buffer_placeholder, fill_buffer_rand64_test )
{
    const double expected[] = { 0.34, 0.20, 0.14 };

    RandomContext64 context;
    InitRandomContext64_WithSeed( &context, 1337ULL );

    int size = 3;
    double *buffer = ( double * )calloc( size, sizeof( double ) );

    int ret = fill_buffer_rand64( &context, buffer, size );

    EXPECT_EQ( ret, 0 );
    ASSERT_THAT( std::vector<double>( buffer, buffer + size ), ::testing::Pointwise( ::testing::DoubleNear( 0.01 ),
                                                                                     expected ) );

    free( buffer );
}

TEST( buffer_placeholder, fill_buffer_null_pointer_test )
{
    RandomContext16 context16;
    InitRandomContext16( &context16 );

    RandomContext32 context32;
    InitRandomContext32( &context32 );

    RandomContext64 context64;
    InitRandomContext64( &context64 );

    RandomContext1024 context1024;
    InitRandomContext1024( &context1024 );

    double *buffer = 0;
    int size = 10, ret = 0;

    ret = fill_buffer_xs16( &context16, buffer, size );
    EXPECT_EQ( ret, -1 );

    ret = fill_buffer_xs32( &context32, buffer, size );
    EXPECT_EQ( ret, -1 );

    ret = fill_buffer_xs64( &context64, buffer, size );
    EXPECT_EQ( ret, -1 );

    ret = fill_buffer_xs1024( &context1024, buffer, size );
    EXPECT_EQ( ret, -1 );

    ret = fill_buffer_rand16( &context16, buffer, size );
    EXPECT_EQ( ret, -1 );

    ret = fill_buffer_rand32( &context32, buffer, size );
    EXPECT_EQ( ret, -1 );

    ret = fill_buffer_rand64( &context64, buffer, size );
    EXPECT_EQ( ret, -1 );
}

TEST( buffer_placeholder, fill_buffer_zero_size_test )
{
    RandomContext16 context16;
    InitRandomContext16( &context16 );

    RandomContext32 context32;
    InitRandomContext32( &context32 );

    RandomContext64 context64;
    InitRandomContext64( &context64 );

    RandomContext1024 context1024;
    InitRandomContext1024( &context1024 );

    double *buffer = ( double * )calloc( 10, sizeof( double ) );
    int size = 0, ret = 0;

    ret = fill_buffer_xs16( &context16, buffer, size );
    EXPECT_EQ( ret, -1 );

    ret = fill_buffer_xs32( &context32, buffer, size );
    EXPECT_EQ( ret, -1 );

    ret = fill_buffer_xs64( &context64, buffer, size );
    EXPECT_EQ( ret, -1 );

    ret = fill_buffer_xs1024( &context1024, buffer, size );
    EXPECT_EQ( ret, -1 );

    ret = fill_buffer_rand16( &context16, buffer, size );
    EXPECT_EQ( ret, -1 );

    ret = fill_buffer_rand32( &context32, buffer, size );
    EXPECT_EQ( ret, -1 );

    ret = fill_buffer_rand64( &context64, buffer, size );
    EXPECT_EQ( ret, -1 );

    free( buffer );
}