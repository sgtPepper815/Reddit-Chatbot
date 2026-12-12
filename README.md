# Reddit Chatbot

A small language model written from scratch in modern C++20, without any ML libraries.
The goal is to understand every step of how a language model works (tokenization, training data, softmax, loss and gradient descent) by implementing each one myself.

> **Status:** Work in progress. Tokenizer, dataset generation and a basic training loop work. Text generation is not implemented yet.

## Features

- **Tokenizer:** splits text into words and punctuation, builds a vocabulary with special tokens (`<PAD>`, `<UNK>`, `<BOS>`, `<EOS>`), encodes and decodes text
- **Dataset:** turns comments into sliding-window training samples (context → next token), with padding
- **Math:** linear layer, softmax, cross-entropy loss, numerical gradients
- **Training:** gradient descent through an exchangeable optimizer

## Build

Requirements: CMake ≥ 3.20 and a C++20 compiler (MSVC, GCC or Clang).

No training data is included, because the licensing of scraped Reddit comments is unclear. Use your own text instead: before building, create data/comments.txt with one comment per line. Any plain text works, Reddit or not. The build copies the data folder next to the executable.

```bash
cmake -S . -B build
cmake --build build
./build/RedditChatter
```

## Project structure

```
include/
  tokenizer.h     Tokenizer and special tokens
  dataset.h       Training samples from encoded text
  data_loader.h   Loads the text file
  optimizer.h     Optimizer interface and SGD
  math_utils.h    Linear layer, softmax, loss, gradients
src/
  main.cpp        Entry point and error handling
  tokenizer.cpp
  dataset.cpp
```

## Design decisions

- **Separation of concerns:** loading, tokenizing, building samples and the math are separate units, each with a single responsibility. Together they form a pipeline: text → tokens → IDs → samples → model.
- **Encapsulation and invariants:** the tokenizer's vocabulary is private. The constructor guarantees that the special tokens always exist, so the rest of the code doesn't need defensive checks.
- **Strategy pattern for optimizers:** the training loop depends only on the `Optimizer` interface, not on a concrete algorithm. Adding another optimizer means adding a class, not changing the loop. The base class deletes copying to prevent object slicing, and concrete optimizers follow the Rule of 0.
- **Error handling:** errors are reported with exceptions where they occur (`std::invalid_argument` for invalid arguments, `std::runtime_error` for I/O problems) and caught once in `main()`. Files are closed automatically through RAII.

## Roadmap

- [ ] Observer pattern for training events (logging decoupled from the training loop)
- [ ] `Trainer` class with dependency injection of optimizer and listeners
- [ ] Layers as Composite pattern (`Linear`, `Softmax`, `Sequential`)
- [ ] Train on the real dataset instead of the toy example
- [ ] Backpropagation instead of numerical gradients
- [ ] Text generation
- [ ] Unit tests with GoogleTest