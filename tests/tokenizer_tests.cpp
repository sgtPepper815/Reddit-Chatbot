#include <gtest/gtest.h>
#include <tokenizer.h>

TEST(TokenizerTest, TokenizeSimpleSentence)
{
    Tokenizer tokenizer;
    const std::string text = "hello reddit, how are you?";
    tokenizer.buildVocabulary({text});

    EXPECT_EQ(tokenizer.decode(tokenizer.encode(text)), text);
}

TEST(TokenizerTest, UnknownWordBecomesUnk)
{
    Tokenizer tokenizer;
    tokenizer.buildVocabulary({"hello"});

    const auto ids = tokenizer.encode("goodbye");

    ASSERT_EQ(ids.size(), 1u);
    EXPECT_EQ(ids[0], SpecialTokens::UNK);
}