#include "matrix.h"

Matrix::Matrix(size_t rows, size_t columns, float initialValue)
    : m_rows(rows), m_columns(columns), m_data(rows * columns, initialValue)
{
}

Matrix::Matrix(const std::vector<std::vector<float>>& values)
{
    if (values.empty())
    {
        m_rows = 0;
        m_columns = 0;
        return;
    }

    m_rows = values.size();
    m_columns = values[0].size();

    m_data.reserve(m_rows * m_columns);

    for (const auto& row : values)
    {
        if (row.size() != m_columns)
        {
            throw std::invalid_argument("Rows in given data are not of equal length!");
        }

        m_data.insert(m_data.end(), row.begin(), row.end());
    }
}

Matrix Matrix::random(size_t rows, size_t columns, float min, float max, std::mt19937& rng)
{
    if (min > max)
    {
        throw std::invalid_argument("Max must be greater than min!");
    }

    std::uniform_real_distribution<float> dist(min, max);
    Matrix result(rows, columns);

    for (size_t i = 0; i < result.rows(); i++)
    {
        for (size_t j = 0; j < result.columns(); j++)
        {
            result(i, j) = dist(rng);
        }
    }

    return result;
}

std::vector<float> multiply(const Matrix& matrix, std::span<const float> vec)
{
    if (vec.size() != matrix.columns())
    {
        throw std::invalid_argument("Vector size needs to be equal to the matrix columns size!");
    }

    std::vector<float> result(matrix.rows(), 0.0f);

    for (size_t i = 0; i < matrix.rows(); i++)
    {
        for (size_t j = 0; j < matrix.columns(); j++)
        {
            result[i] += matrix(i, j) * vec[j];
        }
    }

    return result;
}
