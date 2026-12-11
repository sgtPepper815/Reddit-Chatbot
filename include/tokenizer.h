#pragma once
#include "pch.h"

namespace SpecialTokens
{
	constexpr int PAD = 0;
	constexpr int UNK = 1;
	constexpr int BOS = 2;
	constexpr int EOS = 3;

	// must match id above
	constexpr std::array<std::string_view, 4> NAMES = { "<PAD>", "<UNK>", "<BOS>", "<EOS>" };
}

class Tokenizer
{
public:
	Tokenizer() { initSpecialTokens(); }
	std::vector<std::string> tokenize(const std::string& text);

	std::unordered_map<std::string, int> tokenToId;
	std::vector<std::string> idToToken;

	void buildVocabulary(const std::vector<std::string>& comments);

	size_t getVocabSize() const { return tokenToId.size(); }
	const std::vector<std::string> getVocabulary() const;

	std::vector<int> encode(const std::string& text);
	std::string decode(const std::vector<int>& ids) const;

private:
	void addToken(const std::string& token);
	void initSpecialTokens();
};