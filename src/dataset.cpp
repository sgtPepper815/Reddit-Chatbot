#include <pch.h>
#include <dataset.h>
#include <tokenizer.h>

namespace
{
	// Appends training samples to the output vector based on the provided tokens and context size.
	void appendSamples(std::span<const int> tokens, size_t contextSize, std::vector<TrainingSample>& out)
	{
		for (size_t i = 0; i + contextSize < tokens.size(); i++)
		{
			auto window = tokens.subspan(i, contextSize);
			TrainingSample& sample = out.emplace_back();
			sample.input.assign(window.begin(), window.end());
			sample.target = tokens[i + contextSize];
		}
	}

	void validateContextSize(size_t contextSize)
	{
		if (contextSize == 0)
		{
			throw std::invalid_argument("Context size must be greater than 0.");
		}
	}
}

std::vector<TrainingSample> Dataset::createSamples(const std::vector<int>& encodedTokens, size_t contextSize)
{
	validateContextSize(contextSize);

	std::vector<TrainingSample> samples;
	size_t windowCount = encodedTokens.size() > contextSize
		? encodedTokens.size() - contextSize
		: 0;

	samples.reserve(windowCount);

	appendSamples(encodedTokens, contextSize, samples);
	return samples;
}

std::vector<TrainingSample> Dataset::buildDataset(const std::vector<std::string>& comments, const Tokenizer& tokenizer, size_t contextSize)
{
	validateContextSize(contextSize);

	std::vector<TrainingSample> result;
	std::vector<int> tokens;

	for (auto& comment : comments)
	{
		const auto encoded = tokenizer.encode(comment);
		
		tokens.clear();
		tokens.resize(contextSize - 1, SpecialTokens::PAD); // add padding to the beginning of the sequence
		tokens.push_back(SpecialTokens::BOS);
		tokens.insert(tokens.end(), encoded.begin(), encoded.end());
		tokens.push_back(SpecialTokens::EOS);
		
		appendSamples(tokens, contextSize, result);
	}

	return result;
}


