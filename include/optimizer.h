#pragma once
#include "pch.h"

using Matrix = std::vector<std::vector<float>>;

class Optimizer
{
public:
    virtual void step(Matrix& weights, const Matrix& gradients) = 0;
    virtual ~Optimizer() = default;

    // rule of 5
    Optimizer(const Optimizer&) = delete;
    Optimizer& operator=(const Optimizer&) = delete;

protected:
    Optimizer() = default;
};

class SGD final : public Optimizer
{
public:
    explicit SGD(float learningRate) : mLearningRate(learningRate)
    {
        if (learningRate <= 0)
        {
            throw std::invalid_argument("Learning Rate must be greater than 0!");
        }
    }
    void step(Matrix& weights, const Matrix& gradients) override
    {
        size_t N = weights.size();

        for (size_t i = 0; i < N; i++)
        {
            for (size_t j = 0; j < weights[i].size(); j++)
            {
                weights[i][j] = weights[i][j] - gradients[i][j] * mLearningRate;
            }
        }
    }

private:
    float mLearningRate = 0;
};