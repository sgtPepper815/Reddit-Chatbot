#pragma once
#include "pch.h"

class Matrix
{
public:
    Matrix(size_t rows, size_t columns, float initialValue = 0.0f);
    explicit Matrix(const std::vector<std::vector<float>>& values);

    size_t rows() const { return m_rows; }
    size_t columns() const { return m_columns; }

    float& operator()(size_t row, size_t col) { return m_data[row * m_columns + col]; }
    float operator()(size_t row, size_t col) const { return m_data[row * m_columns + col]; }

private:
    size_t m_rows;
    size_t m_columns;
    std::vector<float> m_data;
};

std::vector<float> multiply(const Matrix& matrix, const std::vector<float>& vec);