#include <linear.h>

Linear::Linear(size_t inputSize, size_t outputSize, std::mt19937& rng)
    : m_weights(Matrix::random(outputSize, inputSize, -0.1f, 0.1f, rng)), m_bias(outputSize, 0.0f)
{
}

std::vector<float> Linear::forward(std::span<const float> input) const
{
    std::vector<float> result = multiply(m_weights, input);
    for (size_t i = 0; i < result.size(); i++)
    {
        result[i] += m_bias[i];
    }
    return result;
}
