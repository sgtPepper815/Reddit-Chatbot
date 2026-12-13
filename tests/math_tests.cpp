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