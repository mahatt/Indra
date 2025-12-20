#pragma once

#include <cmath>
#include <random>

// Layer Implementation
template<typename T>
Layer<T>::Layer(int inputSize, int outputSize, 
                std::unique_ptr<ActivationFunction<T>> activation,
                std::unique_ptr<WeightInitializer<T>> initializer)
    : activation(std::move(activation)), 
      initializer(std::move(initializer)), 
      inputSize(inputSize), 
      outputSize(outputSize) {
    // Use injected initializer to set weights and biases
    weights = this->initializer->initializeWeights(outputSize, inputSize);
    biases = this->initializer->initializeBiases(outputSize);
    delta.resize(outputSize, T(0));
}

template<typename T>
Layer<T>::~Layer() {
    // Smart pointers automatically clean up
}

template<typename T>
std::vector<T> Layer<T>::forward(const std::vector<T>& input) {
    this->input = input;
    std::vector<T> z(outputSize, T(0));

    for (int i = 0; i < outputSize; ++i) {
        for (int j = 0; j < inputSize; ++j) {
            z[i] += weights[i][j] * input[j];
        }
        z[i] += biases[i];
    }

    output = activation->activate(z);
    return output;
}

template<typename T>
std::vector<T> Layer<T>::backward(const std::vector<T>& gradOutput, T learningRate) {
    std::vector<T> activation_grad = activation->derivative(output);
    
    for (int i = 0; i < outputSize; ++i) {
        delta[i] = gradOutput[i] * activation_grad[i];
    }

    std::vector<T> gradInput(inputSize, T(0));
    for (int j = 0; j < inputSize; ++j) {
        for (int i = 0; i < outputSize; ++i) {
            gradInput[j] += delta[i] * weights[i][j];
        }
    }

    // Update weights and biases
    for (int i = 0; i < outputSize; ++i) {
        for (int j = 0; j < inputSize; ++j) {
            weights[i][j] -= learningRate * delta[i] * input[j];
        }
        biases[i] -= learningRate * delta[i];
    }

    return gradInput;
}

template<typename T>
std::vector<T> Layer<T>::getWeights() const {
    std::vector<T> result;
    for (const auto& row : weights) {
        result.insert(result.end(), row.begin(), row.end());
    }
    return result;
}

template<typename T>
std::vector<T> Layer<T>::getBiases() const {
    return biases;
}
