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
    const std::vector<float> vec{1, 0, -1};
    EXPECT_EQ(multiply(m, vec), (std::vector<float>{-2.0f, -2.0f}));
}

TEST(MatrixTest, MultiplyMatrixWithVectorOfWrongSize)
{
    Matrix m({{1, 2, 3}, {4, 5, 5}});
    const std::vector<float> vec{1, 0};
    EXPECT_THROW(multiply(m, vec), std::invalid_argument);
}

TEST(MatrixTest, RandomMatrixCheckMinAndMax)
{
    std::mt19937 rng(42);
    Matrix m = Matrix::random(100, 100, -2.0f, 2.0f, rng);

    for (size_t i = 0; i < m.rows(); i++)
    {
        for (size_t j = 0; j < m.columns(); j++)
        {
            EXPECT_GE(m(i, j), -2.0f);
            EXPECT_LT(m(i, j), 2.0f);
        }
    }
}

TEST(MatrixTest, RandomMatrixWithSameSeedAreEqual)
{
    // because this is not a dice - one generator would continue its sequence for the second matrix
    std::mt19937 rng1(42);
    std::mt19937 rng2(42);
    const Matrix m = Matrix::random(2, 3, -2.0f, 2.0f, rng1);
    const Matrix n = Matrix::random(2, 3, -2.0f, 2.0f, rng2);

    for (size_t i = 0; i < m.rows(); i++)
    {
        for (size_t j = 0; j < m.columns(); j++)
        {
            EXPECT_EQ(m(i, j), n(i, j));
        }
    }
}

TEST(MatrixTest, RowFunctionReturnsCorrectValues)
{
    const Matrix m({{1.0f, 2.0f, 3.0f}, {4.0f, 5.0f, 6.0f}});

    const auto row = m.row(1);

    ASSERT_EQ(row.size(), 3u);
    EXPECT_EQ(std::vector<float>(row.begin(), row.end()), (std::vector<float>{4.0f, 5.0f, 6.0f}));
}