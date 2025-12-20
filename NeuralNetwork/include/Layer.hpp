#pragma once

#include <vector>
#include <memory>
#include "ActivationFunction.hpp"
#include "WeightInitializer.hpp"

// Layer class template represents a single layer in the neural network
template<typename T>
class Layer {
private:
    std::unique_ptr<ActivationFunction<T>> activation;
    std::unique_ptr<WeightInitializer<T>> initializer;
    int inputSize, outputSize;
    std::vector<std::vector<T>> weights;
    std::vector<T> biases;
    std::vector<T> input;
    std::vector<T> output;
    std::vector<T> delta;

public:
    /**
     * @brief Constructor with custom weight initializer (dependency injection)
     * @param inputSize Number of input neurons
     * @param outputSize Number of output neurons
     * @param activation Unique pointer to activation function (ownership transferred)
     * @param initializer Unique pointer to weight initializer (ownership transferred)
     */
    Layer(int inputSize, int outputSize, 
          std::unique_ptr<ActivationFunction<T>> activation,
          std::unique_ptr<WeightInitializer<T>> initializer);
    
    // Destructor - automatically cleans up smart pointers
    ~Layer();

    // Forward pass through the layer
    std::vector<T> forward(const std::vector<T>& input);
    
    // Backward pass for backpropagation
    std::vector<T> backward(const std::vector<T>& gradOutput, T learningRate);
    
    // Getters for weights and biases
    std::vector<T> getWeights() const;
    std::vector<T> getBiases() const;
};

#include "Layer_impl.hpp"
