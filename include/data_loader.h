#pragma once

#include <fstream>
#include <string>
#include <vector>

namespace DataLoader
{
	inline std::vector<std::string> loadData(const std::string& path)
	{
		std::vector<std::string> result;

		std::string sentence;

		std::ifstream file(path);

		if (!file)
		{
			std::cout << "Cannot open data file!" << std::endl;
		}

		while (std::getline(file, sentence))
		{
			result.push_back(sentence);
		}

		file.close();

		return result;
	}
};