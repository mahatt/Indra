#pragma once

#include <vector>
#include <iostream>
#include <memory>
#include "Layer.hpp"
#include "LossFunction.hpp"
#include "WeightInitializer.hpp"

// Neural Network class template manages layers and training
template<typename T>
class NeuralNetwork {
private:
    std::vector<std::unique_ptr<Layer<T>>> layers;
    std::vector<std::unique_ptr<ActivationFunction<T>>> activations;
    std::vector<std::unique_ptr<WeightInitializer<T>>> initializers;
    T learningRate;

public:
    /**
     * @brief Constructor with optional learning rate
     * @param learningRate Learning rate for gradient descent (default 0.01)
     */
    NeuralNetwork(T learningRate = T(0.01));
    
    /**
     * @brief Destructor - automatically cleans up all smart pointers
     */
    ~NeuralNetwork();

    /**
     * @brief Add a new layer to the network with custom weight initializer
     * @param inputSize Number of input neurons
     * @param outputSize Number of output neurons
     * @param activation Unique pointer to activation function (ownership transferred)
     * @param initializer Unique pointer to weight initializer (ownership transferred)
     */
    void addLayer(int inputSize, int outputSize, 
                  std::unique_ptr<ActivationFunction<T>> activation, 
                  std::unique_ptr<WeightInitializer<T>> initializer);
    
    /**
     * @brief Add a new layer with default He initializer (for ReLU-based networks)
     * @param inputSize Number of input neurons
     * @param outputSize Number of output neurons
     * @param activation Unique pointer to activation function (ownership transferred)
     */
    void addLayer(int inputSize, int outputSize, 
                  std::unique_ptr<ActivationFunction<T>> activation);
    
    // Forward pass through the network
    std::vector<T> forward(const std::vector<T>& input);
    
    // Backward pass for backpropagation (used internally by train)
    void backward(const std::vector<T>& target);
    
    // Train the network on training data for specified epochs
    void train(const std::vector<std::vector<T>>& trainingData,
               const std::vector<std::vector<T>>& labels,
               int epochs);
    
    // Make prediction on new input
    std::vector<T> predict(const std::vector<T>& input);

    // Calculate loss between output and target
    T calculateLoss(const std::vector<T>& output, const std::vector<T>& target);
    
    // Set learning rate
    void setLearningRate(T lr) { learningRate = lr; }
};

#include "NeuralNetwork_impl.hpp"
