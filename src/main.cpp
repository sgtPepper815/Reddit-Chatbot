#include <data_loader.h>
#include <dataset.h>
#include <embedding.h>
#include <math_utils.h>
#include <matrix.h>
#include <optimizer.h>
#include <pch.h>
#include <tokenizer.h>
#include <linear.h>

namespace
{
void runChatbot()
{
    // DATA
    const auto data = DataLoader::loadData("data/comments.txt");

    if (data.empty())
    {
        throw std::runtime_error("Dataset is empty!");
    }
    // /DATA

    // TOKENIZE
    Tokenizer tokenizer;

    tokenizer.buildVocabulary(data);
    std::cout << "Vocabulary size: " << tokenizer.getVocabSize() << "\n";

    const size_t embeddingDim = 16;
    std::mt19937 rng(42);
    const Matrix tokenEmbedding = Matrix::random(tokenizer.getVocabSize(), embeddingDim, -0.1f, 0.1f, rng);

    std::cout << "Embedding: " << tokenEmbedding.rows() << " x " << tokenEmbedding.columns() << "\n";

    // /TOKENIZE
    const std::string toBeEncoded = "hermanmo me no gustas tu.";
    std::vector<int> encoded = tokenizer.encode(toBeEncoded);

    Dataset dataset;
    constexpr size_t c_contextSize = 4;
    auto samples = dataset.buildDataset(data, tokenizer, c_contextSize);

    const auto contextEmbedding = embedContext(tokenEmbedding, samples[0].input);

    constexpr size_t c_hiddenSize = 64;
    Linear hiddenLayer(c_contextSize * embeddingDim, c_hiddenSize, rng);

    // hiddenOutput = W * input + bias
    const auto hiddenOutput = hiddenLayer.forward(contextEmbedding);
    const auto activatedOutput = MathUtils::relu(hiddenOutput);

    Linear outputLayer(c_hiddenSize, tokenizer.getVocabSize(), rng);
    const auto logits = outputLayer.forward(activatedOutput);

    std::cout << "Hidden layer output size: " << hiddenOutput.size() << "\n";
    std::cout << "Logits vector size: " << logits.size() << "\n";

    std::vector<float> probabilities = MathUtils::softmax(logits);

    // sanity check
    float all = 0;
    for (auto& prob : probabilities)
    {
        all += prob;
    }
    std::cout << all << "\n";

    TrainingSample first = samples[0];

    float loss = MathUtils::crossEntropy(probabilities, first.target);

    std::cout << "Probability: " << probabilities[first.target] << "\n";
    std::cout << "Loss: " << loss << "\n";

    // EMBEDDING
    // /EMBEDDING

    // LINEAR LAYER
    // /LINEAR LAYER

    // SOFTMAX
    // /SOFTMAX

    // LOSS
    // /LOSS

    // LEARNING
    // /LEARNING
}

} // namespace

int main() // NOLINT(bugprone-exception-escape): all exceptions are caught in main
{
    try
    {
        runChatbot();
    }
    catch (const std::exception& e)
    {
        std::cerr << "Error: " << e.what() << "\n";
        return 1;
    }
    catch (...)
    {
        std::cerr << "Unknown error\n";
        return 1;
    }

    return 0;
}