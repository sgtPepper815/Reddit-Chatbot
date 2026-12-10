#include <tokenizer.h>
#include <iostream>
#include <cctype>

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
	initSpecialTokens(); // Initialize special tokens before building the vocabulary

	for (const auto& comment : comments)
	{
		auto tokens = tokenize(comment);
		for (const auto& token : tokens)
		{
			addToken(token);
		}
	}
}

const std::vector<std::string> Tokenizer::getVocabulary() const
{
	return idToToken;
}

void Tokenizer::addToken(const std::string& token)
{
	if (!tokenToId.contains(token)) // we only add the token if it doesn't already exist in the map
	{
		// we set the id to the current size of idToToken, which will be the next available index
		int id = static_cast<int>(idToToken.size());
		tokenToId[token] = id;
		idToToken.push_back(token);
	}
}

void Tokenizer::initSpecialTokens()
{
	addToken("<PAD>"); // Padding token
	addToken("<UNK>"); // Unknown token
	addToken("<BOS>"); // Beginning of sequence token
	addToken("<EOS>"); // End of sequence token
}
