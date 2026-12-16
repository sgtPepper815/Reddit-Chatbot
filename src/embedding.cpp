#include <embedding.h>
#include <stdexcept>

std::vector<float> embedContext(const Matrix& embedding, std::span<const int> tokenIds)
{
    std::vector<float> result;
    result.reserve(tokenIds.size() * embedding.columns());

    for (int id : tokenIds)
    {
        if (id < 0 || static_cast<size_t>(id) >= embedding.rows())
        {
            throw std::out_of_range("Token id " + std::to_string(id) + " out of range (vocab size " +
                                    std::to_string(embedding.rows()) + ")");
        }

        std::span<const float> row = embedding.row(static_cast<size_t>(id));

        result.insert(result.end(), row.begin(), row.end());
    }

    return result;
}