#include <gtest/gtest.h>
#include <linear.h>

TEST(LinearTest, ForwardComputesWeightsTimesInputPlusBias)
{
    const Linear layer(Matrix({{1.0f, 2.0f}, {3.0f, 4.0f}}), {0.5f, -1.0f});
    const std::vector<float> input = {1.0f, 1.0f};

    // row 0: 1 + 2 + 0.5 = 3.5,  row 1: 3 + 4 - 1 = 6.0
    EXPECT_EQ(layer.forward(input), (std::vector<float>{3.5f, 6.0f}));
}

TEST(LinearTest, WrongInputSizeThrows)
{
    const Linear layer(Matrix({{1.0f, 2.0f}, {3.0f, 4.0f}}), {0.0f, 0.0f});
    const std::vector<float> input = {1.0f, 1.0f, 1.0f};

    EXPECT_THROW(layer.forward(input), std::invalid_argument);
}

TEST(LinearTest, MismatchedBiasSizeThrows)
{
    EXPECT_THROW(Linear(Matrix({{1.0f, 2.0f}, {3.0f, 4.0f}}), {0.0f}), std::invalid_argument);
}

TEST(LinearTest, RandomLayerHasRequestedSizes)
{
    std::mt19937 rng(42);
    const Linear layer(64, 32, rng);

    EXPECT_EQ(layer.inputSize(), 64u);
    EXPECT_EQ(layer.outputSize(), 32u);
    EXPECT_EQ(layer.forward(std::vector<float>(64, 1.0f)).size(), 32u);
}