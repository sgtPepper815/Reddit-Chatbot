#pragma once
#include "pch.h"
#include "matrix.h"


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

        for (size_t i = 0; i < weights.rows(); i++)
        {
            for (size_t j = 0; j < weights.columns(); j++)
            {
                weights(i, j) -= gradients(i,j) * mLearningRate;
            }
        }
    }

private:
    float mLearningRate = 0;
};