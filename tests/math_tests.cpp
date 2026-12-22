#include <gtest/gtest.h>
#include <math_utils.h>


TEST(MathTests, ProbabilitiesSumToOne)
{
    const std::vector<float> logits = {1, 5, 13};

    std::vector<float> probabilities = MathUtils::softmax(logits);

    float result = 0;
    for (const auto& prob : probabilities)
    {
        result += prob;
    }

    EXPECT_NEAR(result, 1.0f, 1e-6f);
}

TEST(MathTests, ReluTest)
{
    const std::vector<float> input = {-1.5f, 5.0f, -13.0f, 0.0f};

    std::vector<float> result = MathUtils::relu(input);

    EXPECT_EQ(result[0], 0.0f);
    EXPECT_EQ(result[1], 5.0f);
    EXPECT_EQ(result[2], 0.0f);
    EXPECT_EQ(result[3], 0.0f);
}

TEST(MathTests, ReluEmptyInputTest)
{
    const std::vector<float> input = {};

    std::vector<float> result = MathUtils::relu(input);

    EXPECT_TRUE(result.empty());
}