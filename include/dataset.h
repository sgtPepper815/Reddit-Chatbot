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
    std::vector<TrainingSample> createSamples(const std::vector<int>& encodedTokens, size_t contextSize);
    std::vector<TrainingSample> buildDataset(const std::vector<std::string>& comments, const Tokenizer& tokenizer,
                                             size_t contextSize);

private:
};