# Reddit Chatbot

A small language model written from scratch in C++20, without any ML libraries, to understand every step myself: tokenization, training samples, softmax, loss and gradient descent.

> **Status:** work in progress. Tokenizer, dataset and a basic training loop work. Text generation is not implemented yet.

## Build and run

Requires CMake ≥ 3.20 and a C++20 compiler (MSVC, GCC or Clang). GoogleTest is downloaded automatically.

```bash
cmake -S . -B build
cmake --build build
ctest --test-dir build        # run the unit tests
./build/RedditChatter
```

No training data is included, because the licensing of scraped Reddit comments is unclear. Put your own text in `data/comments.txt`, one comment per line.

Optional: `-DENABLE_CLANG_TIDY=ON` runs clang-tidy during the build.

## Design decisions

- **Library + executable:** the logic lives in `chatbot_core`, used by both the program and the tests.
- **Encapsulation and invariants:** the tokenizer's vocabulary is private and always contains the special tokens. `Matrix` stores its values in one contiguous array and is always rectangular; invalid input throws.
- **Strategy pattern:** the training loop depends only on the `Optimizer` interface. The base class prevents copying (no object slicing), concrete optimizers follow the Rule of 0.
- **Error handling:** exceptions where errors occur, caught once in `main()`. Resources are released through RAII.
- **Tests:** GoogleTest unit tests for tokenizer, dataset, matrix and softmax, including edge cases.

## Roadmap

- [x] Unit tests with GoogleTest
- [x] `Matrix` class
- [ ] Embedding and hidden layers, layers as Composite pattern
- [ ] Backpropagation instead of numerical gradients
- [ ] Train on real data, text generation
- [ ] `Trainer` class with Observer for training events