#pragma once
#include <vector>
#include <string>
#include <unordered_map>

class Tokenizer
{
public:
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