#include <linear.h>

Linear::Linear(size_t inputSize, size_t outputSize, std::mt19937& rng)
    : m_weights(Matrix::random(outputSize, inputSize, -0.1f, 0.1f, rng)), m_bias(outputSize, 0.0f)
{
}

Linear::Linear(Matrix weights, std::vector<float> bias) : m_weights(std::move(weights)), m_bias(std::move(bias))
{
    if (m_bias.size() != m_weights.rows())
    {
        throw std::invalid_argument("Bias size must match the number of output neurons");
    }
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
