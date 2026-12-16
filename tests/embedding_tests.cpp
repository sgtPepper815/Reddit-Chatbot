#include <embedding.h>
#include <gtest/gtest.h>

TEST(EmbeddingTest, ConcatenatesRowsInContextOrder)
{
    const Matrix embedding({{0.0f, 1.0f}, {2.0f, 3.0f}, {4.0f, 5.0f}});
    const std::vector<int> ids = {2, 0};

    const auto result = embedContext(embedding, ids);

    EXPECT_EQ(result, (std::vector<float>{4.0f, 5.0f, 0.0f, 1.0f}));
}

TEST(EmbeddingTest, IdEqualToVocabSizeThrows)
{
    const Matrix embedding({{0.0f, 1.0f}, {2.0f, 3.0f}, {4.0f, 5.0f}});
    const std::vector<int> ids = {3};

    EXPECT_THROW(embedContext(embedding, ids), std::out_of_range);
}

TEST(EmbeddingTest, NegativeIdThrows)
{
    const Matrix embedding({{0.0f, 1.0f}, {2.0f, 3.0f}, {4.0f, 5.0f}});
    const std::vector<int> ids = {-1};

    EXPECT_THROW(embedContext(embedding, ids), std::out_of_range);
}