#include <gtest/gtest.h>
#include <tokenizer.h>
#include <dataset.h>


TEST(DatasetTest, ShortCommentIsPaddedAndFramed)
{
    const std::vector<std::string> comments = {"a b"};

    Tokenizer tokenizer;
    tokenizer.buildVocabulary(comments);

    const size_t contextSize = 2;
    Dataset dataset;
    const auto samples = dataset.buildDataset(comments, tokenizer, contextSize);
    ASSERT_EQ(samples.size(), 3u);

    const int a = tokenizer.encode("a")[0];
    const int b = tokenizer.encode("b")[0];

     // [PAD, BOS] -> a
    EXPECT_EQ(samples[0].input, (std::vector<int>{SpecialTokens::PAD, SpecialTokens::BOS}));
    EXPECT_EQ(samples[0].target, a);

    // [BOS, a] -> b
    EXPECT_EQ(samples[1].input, (std::vector<int>{SpecialTokens::BOS, a}));
    EXPECT_EQ(samples[1].target, b);

    // [a, b] -> EOS
    EXPECT_EQ(samples[2].input, (std::vector<int>{a, b}));
    EXPECT_EQ(samples[2].target, SpecialTokens::EOS);
}

TEST(DatasetTest, NoSamplesWhenTokensFitExactlyInContext)
{   
    Dataset dataset;
    const std::vector<int> tokens = {1, 2};
    std::vector<TrainingSample> result = dataset.createSamples(tokens, 2);
    EXPECT_TRUE(result.empty());
}

TEST(DatasetTest, ZeroContextSizeThrows)
{
    Dataset dataset;
    EXPECT_THROW(dataset.createSamples({1, 2, 3}, 0), std::invalid_argument);
}

