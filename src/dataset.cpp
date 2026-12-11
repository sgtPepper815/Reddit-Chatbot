#include <pch.h>
#include <dataset.h>
#include <tokenizer.h>

std::vector<TrainingSample> Dataset::createSamples(const std::vector<int>& encodedTokens, size_t contextSize)
{
	if (contextSize == 0)
	{
		throw std::invalid_argument("Context size must be greater than 0.");
	}

	std::vector<TrainingSample> samples;
	size_t windowCount = encodedTokens.size() > contextSize
		? encodedTokens.size() - contextSize
		: 0;

	samples.reserve(windowCount);

	for (size_t i = 0; i < windowCount; i++)
	{
		std::vector<int> window(
			encodedTokens.begin() + i,
			encodedTokens.begin() + (contextSize + i)
		);
		TrainingSample sample;
		sample.input = std::move(window);
		sample.target = encodedTokens.at(contextSize + i);
		samples.push_back(std::move(sample));
	}

	return samples;
}

std::vector<TrainingSample> Dataset::buildDataset(const std::vector<std::string>& comments, Tokenizer& tokenizer, size_t contextSize)
{
	std::vector<TrainingSample> result;

	for (auto& comment : comments)
	{
		std::vector<int> encoded = tokenizer.encode(comment);
		encoded.insert(encoded.begin(), 2); // add BOS (begin of sequence)
		encoded.push_back(3); // add EOS (end of sequence)
		std::vector<TrainingSample> samples = createSamples(encoded, contextSize);
		
		for (auto& s : samples)
		{
			result.push_back(std::move(s));
		}
		
	}

	return result;
}


