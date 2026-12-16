#pragma once
#include "pch.h"

class Matrix
{
public:
    Matrix(size_t rows, size_t columns, float initialValue = 0.0f);
    explicit Matrix(const std::vector<std::vector<float>>& values);

    size_t rows() const { return m_rows; }
    size_t columns() const { return m_columns; }

    static Matrix random(size_t rows, size_t columns, float min, float max, std::mt19937& rng);

    std::span<const float> row(size_t r) const { return {m_data.data() + r * m_columns, m_columns}; }

    float& operator()(size_t row, size_t col) { return m_data[row * m_columns + col]; }
    float operator()(size_t row, size_t col) const { return m_data[row * m_columns + col]; }

private:
    size_t m_rows;
    size_t m_columns;
    std::vector<float> m_data;
};

std::vector<float> multiply(const Matrix& matrix, std::span<const float> vec);