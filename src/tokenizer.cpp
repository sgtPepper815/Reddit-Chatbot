#include <tokenizer.h>
#include <iostream>
#include <cctype>
#include <stdexcept>

// Tokenizes the input text into a vector of strings, splitting on whitespace and punctuation.
std::vector<std::string> Tokenizer::tokenize(const std::string& text)
{
	std::vector<std::string> result;	
	std::string temp = "";

	for (auto& ch : text)
	{
		if (isspace(static_cast<unsigned char>(ch)))
		{
			if (!temp.empty())
			{
				result.push_back(temp);
				temp.clear();
			}
		}
		else if (ispunct(static_cast<unsigned char>(ch)))
		{
			if (!temp.empty())
			{
				result.push_back(temp);
				temp.clear();
			}

			result.push_back(std::string(1, ch));
		}
		else
		{
			temp.push_back(ch);
		}
	}

	if (!temp.empty())
	{
		result.push_back(temp);
	}

	return result;
}

void Tokenizer::buildVocabulary(const std::vector<std::string>& comments)
{
	tokenToId.clear();
	idToToken.clear();
	initSpecialTokens();

	for (const auto& comment : comments)
		for (const auto& token : tokenize(comment))
			addToken(token);
}

const std::vector<std::string> Tokenizer::getVocabulary() const
{
	return idToToken;
}

std::vector<int> Tokenizer::encode(const std::string& text)
{
	std::vector<int> encodedTokens;
	const auto tokenizedText = tokenize(text);

	for (const auto& token : tokenizedText)
	{
		if (tokenToId.contains(token))
		{
			encodedTokens.push_back(tokenToId.at(token));
		}
		else
		{	
			if (!tokenToId.contains("<UNK>"))
			{
				throw std::runtime_error("Special tokens not initialized!");
			}

			encodedTokens.push_back(tokenToId.at("<UNK>"));
		}
	}

	return encodedTokens;
}

std::string Tokenizer::decode(const std::vector<int>& ids) const
{
	std::string decoded;
	std::string previousToken;

	for (int id : ids)
	{
		const std::string& token = idToToken.at(id);
		bool isPunctuation = token.size() == 1 &&
			std::ispunct(static_cast<unsigned char>(token[0]));
		if (!isPunctuation && !decoded.empty() && previousToken != "'")
		{
			decoded.append(" ");
		}

		decoded.append(token);
		previousToken = token;
	}

	return decoded;
}

void Tokenizer::addToken(const std::string& token)
{
	auto [it, inserted] = tokenToId.try_emplace(token, tokenToId.size());
	if (inserted)
	{
		idToToken.push_back(token);
	}
}

void Tokenizer::initSpecialTokens()
{
	for (auto name : SpecialTokens::NAMES)
	{
		addToken(std::string(name));
	}
}
