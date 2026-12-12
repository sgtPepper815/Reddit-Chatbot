#pragma once
#include "pch.h"

namespace DataLoader
{
inline std::vector<std::string> loadData(const std::string& path)
{
    std::vector<std::string> result;
    std::string sentence;
    std::ifstream file(path);

    if (!file)
    {
        throw std::runtime_error("Could not open dataset: " + path);
    }

    while (std::getline(file, sentence))
    {
        result.push_back(sentence);
    }

    return result;
}
} // namespace DataLoader