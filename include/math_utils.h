#pragma once
#include <vector>
#include <cmath>

namespace MathUtils
{
	// dot product
	inline std::vector<float> linear(const std::vector<float>& input, const std::vector<std::vector<float>>& weights)
	{
		size_t N = weights.size();
		std::vector<float> result;
		result.resize(N);

		for (size_t i = 0; i < N; i++)
		{
			for (size_t j = 0; j < weights[0].size(); j++)
			{
				result[i] += input[j] * weights[i][j];
			}
		}

		return result;
	}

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

	inline float getGradient(
		std::vector<std::vector<float>>& embedding,
		std::vector<std::vector<float>>& weights,
		float& weight,
		float loss,
		int targetID)
	{
		float originalWeight = weight;
		float epsilon = 0.001f;
		weight += epsilon;
		auto newLogits = linear(embedding[0], weights);
		auto newProbabilities = softmax(newLogits);
		float newLoss = crossEntropy(newProbabilities, targetID);
		float gradient = (newLoss - loss) / epsilon;
		weight = originalWeight;

		return gradient;
	}

	inline std::vector<std::vector<float>> generateGradientMatrix(
		std::vector<std::vector<float>>& embedding,
		std::vector<std::vector<float>>& weights,
		float loss,
		int targetID)
	{
		float gradient = 0;
		std::vector<std::vector<float>> gradientMatrix;

		for (auto& row : weights)
		{
			std::vector<float> gradientRow;

			for (auto& weight : row)
			{

				gradient = getGradient(embedding, weights, weight, loss, targetID);
				gradientRow.push_back(gradient);
			}

			gradientMatrix.push_back(gradientRow);
		}

		return gradientMatrix;
	}

	inline void updateWeights(
		std::vector<std::vector<float>>& weights,
		const std::vector<std::vector<float>>& gradientMatrix,
		float learningRate)
	{
		size_t N = weights.size();

		for (size_t i = 0; i < N; i++)
		{
			for (size_t j = 0; j < weights[i].size(); j++)
			{
				weights[i][j] = weights[i][j] - gradientMatrix[i][j] * learningRate;
			}
		}
	}

}