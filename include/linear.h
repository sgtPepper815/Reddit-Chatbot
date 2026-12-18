#pragma once
#include "pch.h"
#include "matrix.h"

class Linear
{
public:
    Linear(size_t inputSize, size_t outputSize, std::mt19937& rng);
    std::vector<float> forward(std::span<const float> input) const;

    size_t inputSize() const { return m_weights.columns(); }
    size_t outputSize() const { return m_weights.rows(); }

private:
    Matrix m_weights;
    std::vector<float> m_bias; 


};