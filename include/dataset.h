#pragma once
#include "pch.h"

struct TrainingSample
{
    std::vector<int> input;
    int target;
};

class Tokenizer;

class Dataset
{
public:
    // Slides a window of contextSize tokens over encodedTokens. Each window becomes the input
    // of one sample, the token right after it becomes the target. No padding is added.
    std::vector<TrainingSample> createSamples(const std::vector<int>& encodedTokens, size_t contextSize);

    // Encodes each comment and frames it as [PAD × (contextSize - 1), BOS, tokens..., EOS],
    // then creates samples from it like createSamples. The padding and BOS let the model learn
    // how a comment starts, the EOS how it ends. Samples never cross comment boundaries.
    std::vector<TrainingSample> buildDataset(const std::vector<std::string>& comments, const Tokenizer& tokenizer,
                                             size_t contextSize);

private:
};