#include "NeuralNetwork.hpp"
#include "WeightInitializer.hpp"
#include <iostream>
#include <vector>
#include <memory>

/**
 * @brief House Price Prediction Inference Example
 * 
 * This example demonstrates predicting house prices based on size and number of bedrooms.
 * It showcases training and inference with different numeric types (float) and initializers.
 * 
 * Network architecture:
 * - Input layer: 2 neurons (size, bedrooms)
 * - Hidden layer 1: 8 neurons with ReLU activation
 * - Hidden layer 2: 4 neurons with ReLU activation
 * - Output layer: 1 neuron with Sigmoid activation (normalized price)
 * 
 * Initializers:
 * - ReLU layers use He initialization (optimized for ReLU)
 * - Sigmoid output layer uses Xavier initialization (optimized for sigmoid)
 */
int main() {
    std::cout << "=== Neural Network Inference Example (using float) ===" << std::endl;
    std::cout << "Predicting normalized house prices" << std::endl << std::endl;

    // Create and train neural network using float precision
    NeuralNetwork<float> nn(0.01f);

    // Network architecture: 2 -> 8 -> 4 -> 1
    // Using He initializer for ReLU hidden layers, Xavier for sigmoid output
    // Smart pointers are used for automatic memory management
    nn.addLayer(2, 8, 
                std::make_unique<ReLU<float>>(), 
                std::make_unique<HeInitializer<float>>());
    
    nn.addLayer(8, 4, 
                std::make_unique<ReLU<float>>(), 
                std::make_unique<HeInitializer<float>>());
    
    nn.addLayer(4, 1, 
                std::make_unique<Sigmoid<float>>(), 
                std::make_unique<XavierInitializer<float>>(1));

    // Training data: [size_normalized, bedrooms_normalized]
    // Output: [price_normalized]
    std::vector<std::vector<float>> trainingData = {
        {0.2f, 0.2f},  // Small house, 1 bedroom
        {0.4f, 0.4f},  // Medium house, 2 bedrooms
        {0.6f, 0.6f},  // Large house, 3 bedrooms
        {0.8f, 0.8f},  // Very large house, 4 bedrooms
        {0.3f, 0.3f},
        {0.5f, 0.5f},
        {0.7f, 0.7f},
        {0.9f, 0.9f}
    };

    std::vector<std::vector<float>> labels = {
        {0.1f},   // Low price
        {0.3f},   // Low-medium price
        {0.5f},   // Medium price
        {0.8f},   // High price
        {0.25f},
        {0.45f},
        {0.65f},
        {0.85f}
    };

    // Train the network
    std::cout << "Training the network for 2000 epochs..." << std::endl;
    nn.train(trainingData, labels, 2000);

    // Inference on new data
    std::cout << "\n=== Making Predictions ===" << std::endl;
    std::cout << "-------------------------------------------" << std::endl;

    std::vector<std::vector<float>> testData = {
        {0.25f, 0.25f},
        {0.35f, 0.35f},
        {0.55f, 0.55f},
        {0.75f, 0.75f},
        {0.95f, 0.95f}
    };

    for (const auto& testPoint : testData) {
        std::vector<float> prediction = nn.predict(testPoint);
        std::cout << "Size: " << testPoint[0] << ", Bedrooms: " << testPoint[1]
                  << " => Predicted Price: " << prediction[0] << std::endl;
    }

    std::cout << "\n=== Additional Single Prediction ===" << std::endl;
    std::vector<float> singleInput = {0.5f, 0.6f};
    std::vector<float> singleOutput = nn.predict(singleInput);
    std::cout << "Input: [" << singleInput[0] << ", " << singleInput[1] << "]" << std::endl;
    std::cout << "Output: " << singleOutput[0] << std::endl;

    return 0;
}
