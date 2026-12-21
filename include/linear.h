#pragma once
#include "pch.h"
#include "matrix.h"

class Linear
{
public:
    // Creates a layer with random weights in [-0.1, 0.1) and all biases set to zero.
    // Advances rng, so creating layers in a different order changes their weights.
    Linear(size_t inputSize, size_t outputSize, std::mt19937& rng);

    /// Creates a layer with the given weights (outputSize × inputSize) and biases (outputSize).
    /// Throws std::invalid_argument if bias.size() != weights.rows().
    Linear(Matrix weights, std::vector<float> bias);

    // Returns W · input + b, with outputSize() values.
    // Throws std::invalid_argument if input.size() != inputSize().
    std::vector<float> forward(std::span<const float> input) const;

    size_t inputSize() const { return m_weights.columns(); }
    size_t outputSize() const { return m_weights.rows(); }

private:
    Matrix m_weights; // outputSize × inputSize, one row per output neuron
    std::vector<float> m_bias; // outputSize


};