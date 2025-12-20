#pragma once

#include <vector>
#include <cmath>

// Base loss function template class
template<typename T>
class LossFunction {
public:
    virtual ~LossFunction() = default;
    virtual T calculate(const std::vector<T>& predicted, const std::vector<T>& actual) = 0;
    virtual std::vector<T> gradient(const std::vector<T>& predicted, const std::vector<T>& actual) = 0;
};

// Mean Squared Error loss function template
template<typename T>
class MSELoss : public LossFunction<T> {
public:
    // Calculate MSE: mean((predicted - actual)^2)
    T calculate(const std::vector<T>& predicted, const std::vector<T>& actual) override {
        T loss = T(0);
        for (size_t i = 0; i < predicted.size(); ++i) {
            T diff = predicted[i] - actual[i];
            loss += diff * diff;
        }
        return loss / T(predicted.size());
    }

    // Gradient of MSE: 2 * (predicted - actual) / n
    std::vector<T> gradient(const std::vector<T>& predicted, const std::vector<T>& actual) override {
        std::vector<T> grad(predicted.size());
        T n = T(predicted.size());
        for (size_t i = 0; i < predicted.size(); ++i) {
            grad[i] = T(2) * (predicted[i] - actual[i]) / n;
        }
        return grad;
    }
};
