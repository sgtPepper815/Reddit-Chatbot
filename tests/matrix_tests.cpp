#include <gtest/gtest.h>
#include <matrix.h>

TEST(MatrixTest, StoresValuesRowMajor)
{
    const Matrix m({{1.0f, 2.0f, 3.0f}, {4.0f, 5.0f, 6.0f}});

    ASSERT_EQ(m.rows(), 2u);
    ASSERT_EQ(m.columns(), 3u);
    EXPECT_FLOAT_EQ(m(0, 2), 3.0f);
    EXPECT_FLOAT_EQ(m(1, 0), 4.0f);
    EXPECT_FLOAT_EQ(m(1, 2), 6.0f);
}

TEST(MatrixTest, UnequalRowLengthsThrow)
{
    EXPECT_THROW(const Matrix m({{1.0f, 2.0f}, {4.0f, 5.0f, 6.0f}}), std::invalid_argument);
}

TEST(MatrixTest, EmptyInputGivesZeroByZero)
{
    Matrix m({});

    EXPECT_EQ(m.rows(), 0u);
    EXPECT_EQ(m.columns(), 0u);
}

TEST(MatrixTest, MultiplyMatrix)
{
    Matrix m({{1, 2, 3}, {4, 5, 6}});
    EXPECT_EQ(multiply(m, {1, 0, -1}), (std::vector<float>{-2.0f, -2.0f}));
}

TEST(MatrixTest, MultiplyMatrixWithVectorOfWrongSize)
{
    Matrix m({{1, 2, 3}, {4, 5, 5}});
    EXPECT_THROW(multiply(m, {1, 0}), std::invalid_argument);
}