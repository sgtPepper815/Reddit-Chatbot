#include <data_loader.h>
#include <dataset.h>
#include <math_utils.h>
#include <optimizer.h>
#include <pch.h>
#include <tokenizer.h>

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

    /*for (int i = 0; i < 100; ++i)
    {
        std::cout << "ID: " << i << " Token: " << tokenizer.idToToken[i] << std::endl;
    }*/
    // /TOKENIZE
    const std::string toBeEncoded = "hermanmo me no gustas tu.";
    std::vector<int> encoded = tokenizer.encode(toBeEncoded);

    Dataset dataset;
    auto samples = dataset.buildDataset(data, tokenizer, 4);

    std::cout << samples.size() << "\n";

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

    std::vector<std::vector<float>> embedding = {{0.2f, 0.5f}, {0.8f, -0.3f}, {-0.4f, 0.7f}, {0.1f, -0.6f}};

    std::vector<std::vector<float>> weights = {
        {0.1f, 0.3f},  // I
        {0.4f, 0.2f},  // love
        {-0.5f, 0.1f}, // hate
        {0.2f, -0.4f}  // Reddit
    };

    // EMBEDDING
    std::vector<int> tokenIDs = {0, 1, 3};
    std::vector<std::vector<float>> result;

    for (int& id : tokenIDs)
    {
        result.push_back(embedding[id]);

        std::cout << vocabulary[id] << " ";
    }
    // /EMBEDDING

    // LINEAR LAYER
    std::vector<float> logits = MathUtils::linear(embedding[0], weights);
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
        auto newLogits = MathUtils::linear(embedding[0], weights);
        auto newProbabilities = MathUtils::softmax(newLogits);
        float newLoss = MathUtils::crossEntropy(newProbabilities, 1);
        auto gradientMatrix = MathUtils::generateGradientMatrix(embedding, weights, newLoss, 1);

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