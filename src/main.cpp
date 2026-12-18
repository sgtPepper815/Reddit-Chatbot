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

    /*for (int i = 0; i < 100; ++i)
    {
        std::cout << "ID: " << i << " Token: " << tokenizer.idToToken[i] << std::endl;
    }*/
    // /TOKENIZE
    const std::string toBeEncoded = "hermanmo me no gustas tu.";
    std::vector<int> encoded = tokenizer.encode(toBeEncoded);

    Dataset dataset;
    constexpr size_t contextSize = 4;
    auto samples = dataset.buildDataset(data, tokenizer, contextSize);

    const auto contextEmbedding = embedContext(tokenEmbedding, samples[0].input);

    constexpr size_t hiddenSize = 64;
    Linear hiddenLayer(contextSize * embeddingDim, hiddenSize, rng);

    const auto hiddenOutput = hiddenLayer.forward(contextEmbedding);
    std::cout << "Hidden layer output size: " << hiddenOutput.size() << "\n";

    std::cout << "Context embedding size: " << contextEmbedding.size() << "\n";

    std::cout << "Samples size: " << samples.size() << "\n";

    for (int i = 0; i < 10; ++i)
    {
        std::cout << "Sample " << i << ": ";
        for (int tokenId : samples[i].input)
        {
            std::cout << tokenId << " ";
        }
        std::cout << "-> Target: " << samples[i].target << "\n";
    }

    std::cout << "To be encoded: " << toBeEncoded << "\n";
    std::string decoded = tokenizer.decode(encoded);
    std::cout << decoded << "\n";

    const std::vector<const char*> vocabulary = {"I", "love", "hate", "Reddit"};

    const Matrix embedding({{0.2f, 0.5f}, {0.8f, -0.3f}, {-0.4f, 0.7f}, {0.1f, -0.6f}});

    Matrix weights({
        {0.1f, 0.3f},  // I
        {0.4f, 0.2f},  // love
        {-0.5f, 0.1f}, // hate
        {0.2f, -0.4f}  // Reddit
    });

    // EMBEDDING
    std::vector<int> tokenIDs = {0, 1, 3};
    // /EMBEDDING

    // LINEAR LAYER
    std::vector<float> logits = multiply(weights, embedding.row(0));
    // /LINEAR LAYER

    // SOFTMAX
    std::vector<float> probabilities = MathUtils::softmax(logits);

    for (auto& prob : probabilities)
    {
        std::cout << "prob: " << prob << "\n";
    }
    // /SOFTMAX

    // LOSS
    float loss = MathUtils::crossEntropy(probabilities, 1);

    std::cout << "loss: " << loss << "\n";
    // /LOSS

    // LEARNING
    float learningRate = 0.1f;
    std::unique_ptr<Optimizer> optimizer = std::make_unique<SGD>(learningRate);

    int iter = 1000;
    while (iter > 0)
    {
        auto newLogits = multiply(weights, embedding.row(0));
        auto newProbabilities = MathUtils::softmax(newLogits);
        float newLoss = MathUtils::crossEntropy(newProbabilities, 1);
        auto gradientMatrix = MathUtils::generateGradientMatrix(embedding.row(0), weights, newLoss, 1);

        if (iter % 100 == 0)
        {
            std::cout << "Loss: " << newLoss << "\n";
        }

        optimizer->step(weights, gradientMatrix);
        iter--;
    }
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