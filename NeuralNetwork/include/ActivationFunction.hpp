#pragma once

#include <vector>
#include <cmath>

// Base activation function template class
template<typename T>
class ActivationFunction {
public:
    virtual ~ActivationFunction() = default;
    virtual std::vector<T> activate(const std::vector<T>& input) = 0;
    virtual std::vector<T> derivative(const std::vector<T>& output) = 0;
};

// ReLU activation function template
template<typename T>
class ReLU : public ActivationFunction<T> {
public:
    std::vector<T> activate(const std::vector<T>& input) override {
        std::vector<T> output = input;
        for (auto& val : output) {
            val = std::max(T(0), val);
        }
        return output;
    }

    std::vector<T> derivative(const std::vector<T>& output) override {
        std::vector<T> grad = output;
        for (auto& val : grad) {
            val = val > T(0) ? T(1) : T(0);
        }
        return grad;
    }
};

// Sigmoid activation function template
template<typename T>
class Sigmoid : public ActivationFunction<T> {
public:
    std::vector<T> activate(const std::vector<T>& input) override {
        std::vector<T> output(input.size());
        for (size_t i = 0; i < input.size(); ++i) {
            output[i] = T(1) / (T(1) + std::exp(-static_cast<double>(input[i])));
        }
        return output;
    }

    std::vector<T> derivative(const std::vector<T>& output) override {
        std::vector<T> grad(output.size());
        for (size_t i = 0; i < output.size(); ++i) {
            grad[i] = output[i] * (T(1) - output[i]);
        }
        return grad;
    }
};
