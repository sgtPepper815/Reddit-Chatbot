#pragma once
#include "matrix.h"
#include "pch.h"

namespace MathUtils
{

inline std::vector<float> softmax(const std::vector<float>& logits)
{
    // get exponential e^logit
    size_t N = logits.size();
    std::vector<float> result;
    float sum = 0;
    result.resize(N);

    for (size_t i = 0; i < N; i++)
    {
        result[i] = std::exp(logits[i]);
        sum += result[i];
    }

    for (size_t i = 0; i < N; i++)
    {
        result[i] = result[i] / sum;
    }

    return result;
}

// cross entropy L = -ln(probability)
inline float crossEntropy(std::vector<float>& probabilities, int targetID)
{
    float L = -std::log(probabilities[targetID]);

    return L;
}

inline float getGradient(std::vector<std::vector<float>>& embedding, Matrix& weights, float& weight, float loss,
                         int targetID)
{
    float originalWeight = weight;
    float epsilon = 0.001f;
    weight += epsilon;
    auto newLogits = multiply(weights, embedding[0]);
    auto newProbabilities = softmax(newLogits);
    float newLoss = crossEntropy(newProbabilities, targetID);
    float gradient = (newLoss - loss) / epsilon;
    weight = originalWeight;

    return gradient;
}

inline Matrix generateGradientMatrix(std::vector<std::vector<float>>& embedding, Matrix& weights, float loss,
                                     int targetID)
{
    Matrix gradientMatrix(weights.rows(), weights.columns());

    for (size_t i = 0; i < weights.rows(); i++)
    {
        for (size_t j = 0; j < weights.columns(); j++)
        {
            gradientMatrix(i, j) = getGradient(embedding, weights, weights(i, j), loss, targetID);
        }
    }

    return gradientMatrix;
}
} // namespace MathUtils