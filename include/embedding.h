#pragma once
#include "matrix.h"

std::vector<float> embedContext(const Matrix& embedding, std::span<const int> tokenIds);