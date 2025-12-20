#include "NeuralNetwork.hpp"
#include "WeightInitializer.hpp"
#include <iostream>
#include <vector>
#include <memory>

/**
 * @brief XOR Training Example
 * 
 * This example demonstrates training a neural network to learn the XOR (exclusive OR) function.
 * XOR is a classic non-linear problem that requires at least one hidden layer to solve.
 * 
 * Network architecture:
 * - Input layer: 2 neurons (x1, x2)
 * - Hidden layer: 4 neurons with ReLU activation
 * - Output layer: 1 neuron with Sigmoid activation
 * 
 * Training data:
 * - 0 XOR 0 = 0
 * - 0 XOR 1 = 1
 * - 1 XOR 0 = 1
 * - 1 XOR 1 = 0
 */
int main() {
    std::cout << "=== Neural Network Training Example (using double) ===" << std::endl;
    std::cout << "Training a network to learn XOR function" << std::endl << std::endl;

    // Create neural network using double precision
    NeuralNetwork<double> nn(0.1); // learning rate = 0.1

    // Build network architecture: 2 -> 4 -> 1
    // Using He initializer (optimized for ReLU)
    // Smart pointers are created and ownership is transferred to the network
    nn.addLayer(2, 4, 
                std::make_unique<ReLU<double>>(), 
                std::make_unique<HeInitializer<double>>());
    
    nn.addLayer(4, 1, 
                std::make_unique<Sigmoid<double>>(), 
                std::make_unique<HeInitializer<double>>());

    // XOR training data
    std::vector<std::vector<double>> trainingData = {
        {0.0, 0.0},
        {0.0, 1.0},
        {1.0, 0.0},
        {1.0, 1.0}
    };

    std::vector<std::vector<double>> labels = {
        {0.0},  // 0 XOR 0 = 0
        {1.0},  // 0 XOR 1 = 1
        {1.0},  // 1 XOR 0 = 1
        {0.0}   // 1 XOR 1 = 0
    };

    // Train the network
    std::cout << "Training for 1000 epochs..." << std::endl;
    nn.train(trainingData, labels, 1000);

    // Test the network
    std::cout << "\n=== Training Complete ===" << std::endl;
    std::cout << "\nTesting predictions:" << std::endl;
    std::cout << "-------------------" << std::endl;

    for (size_t i = 0; i < trainingData.size(); ++i) {
        std::vector<double> prediction = nn.predict(trainingData[i]);
        std::cout << trainingData[i][0] << " XOR " << trainingData[i][1]
                  << " => " << prediction[0]
                  << " (Expected: " << labels[i][0] << ")" << std::endl;
    }

    return 0;
}
