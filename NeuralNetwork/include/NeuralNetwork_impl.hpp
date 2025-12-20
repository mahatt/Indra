#pragma once

#include <iostream>
#include <vector>
#include <memory>
#include "WeightInitializer.hpp"

// NeuralNetwork Template Implementation
template<typename T>
NeuralNetwork<T>::NeuralNetwork(T learningRate)
    : learningRate(learningRate) {}

template<typename T>
NeuralNetwork<T>::~NeuralNetwork() {
    // Smart pointers automatically clean up all resources
}

// Add layer with explicit initializer
template<typename T>
void NeuralNetwork<T>::addLayer(int inputSize, int outputSize, 
                                 std::unique_ptr<ActivationFunction<T>> activation, 
                                 std::unique_ptr<WeightInitializer<T>> initializer) {
    // Create layer with moved pointers (transfer ownership)
    auto activation_ptr = activation.get();
    auto initializer_ptr = initializer.get();
    
    activations.push_back(std::move(activation));
    initializers.push_back(std::move(initializer));
    
    // Create new layer with raw pointers (safe since ownership is held above)
    layers.push_back(std::make_unique<Layer<T>>(
        inputSize, 
        outputSize, 
        std::unique_ptr<ActivationFunction<T>>(activation_ptr), 
        std::unique_ptr<WeightInitializer<T>>(initializer_ptr)
    ));
}

// Add layer with default He initializer
template<typename T>
void NeuralNetwork<T>::addLayer(int inputSize, int outputSize, 
                                 std::unique_ptr<ActivationFunction<T>> activation) {
    auto heInit = std::make_unique<HeInitializer<T>>();
    auto activation_ptr = activation.get();
    auto initializer_ptr = heInit.get();
    
    activations.push_back(std::move(activation));
    initializers.push_back(std::move(heInit));
    
    layers.push_back(std::make_unique<Layer<T>>(
        inputSize, 
        outputSize, 
        std::unique_ptr<ActivationFunction<T>>(activation_ptr), 
        std::unique_ptr<WeightInitializer<T>>(initializer_ptr)
    ));
}

template<typename T>
std::vector<T> NeuralNetwork<T>::forward(const std::vector<T>& input) {
    std::vector<T> output = input;
    for (auto& layer : layers) {
        output = layer->forward(output);
    }
    return output;
}

template<typename T>
void NeuralNetwork<T>::backward(const std::vector<T>& target) {
    MSELoss<T> lossFunc;
    std::vector<T> output = layers.back()->forward(layers.back()->forward(std::vector<T>(1, T(0))));
    std::vector<T> gradOutput = lossFunc.gradient(output, target);

    for (int i = layers.size() - 1; i >= 0; --i) {
        gradOutput = layers[i]->backward(gradOutput, learningRate);
    }
}

template<typename T>
void NeuralNetwork<T>::train(const std::vector<std::vector<T>>& trainingData,
                              const std::vector<std::vector<T>>& labels,
                              int epochs) {
    MSELoss<T> lossFunc;

    for (int epoch = 0; epoch < epochs; ++epoch) {
        T totalLoss = T(0);

        for (size_t i = 0; i < trainingData.size(); ++i) {
            std::vector<T> output = forward(trainingData[i]);
            T loss = lossFunc.calculate(output, labels[i]);
            totalLoss += loss;

            std::vector<T> gradOutput = lossFunc.gradient(output, labels[i]);

            for (int j = layers.size() - 1; j >= 0; --j) {
                gradOutput = layers[j]->backward(gradOutput, learningRate);
            }
        }

        if ((epoch + 1) % 10 == 0) {
            std::cout << "Epoch " << epoch + 1 << "/" << epochs
                      << " - Loss: " << totalLoss / T(trainingData.size()) << std::endl;
        }
    }
}

template<typename T>
std::vector<T> NeuralNetwork<T>::predict(const std::vector<T>& input) {
    return forward(input);
}

template<typename T>
T NeuralNetwork<T>::calculateLoss(const std::vector<T>& output,
                                   const std::vector<T>& target) {
    MSELoss<T> lossFunc;
    return lossFunc.calculate(output, target);
}
