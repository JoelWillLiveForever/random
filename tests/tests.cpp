extern "C"
{
#include <random/xor_shift.h>
}
#include <gtest/gtest.h>

TEST( xor_shift_64, generate_number_test )
{
    unsigned long long value = next_xs64( 1337ULL );
    EXPECT_EQ( value, 4248603512886213755ULL );
}