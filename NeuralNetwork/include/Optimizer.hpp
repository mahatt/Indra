#pragma once

#include <vector>
#include <memory>
#include <cmath>

/**
 * @brief Base Optimizer class template
 * All optimizers inherit from this and implement the updateWeights method
 */
template<typename T>
class Optimizer {
public:
    virtual ~Optimizer() = default;
    
    /**
     * @brief Update weights using the computed gradients
     * @param weights Current weights to update
     * @param gradients Gradient values for each weight
     * @param learningRate Base learning rate
     */
    virtual void updateWeights(std::vector<std::vector<T>>& weights, 
                              const std::vector<std::vector<T>>& gradients,
                              const std::vector<T>& biasBiasGradients,
                              std::vector<T>& biases,
                              T learningRate) = 0;
    
    /**
     * @brief Reset optimizer state (call before training)
     */
    virtual void reset() = 0;
};

/**
 * @brief Standard Stochastic Gradient Descent (SGD)
 * w = w - lr * grad
 */
template<typename T>
class SGD : public Optimizer<T> {
public:
    void updateWeights(std::vector<std::vector<T>>& weights, 
                      const std::vector<std::vector<T>>& gradients,
                      const std::vector<T>& biasGradients,
                      std::vector<T>& biases,
                      T learningRate) override {
        for (size_t i = 0; i < weights.size(); ++i) {
            for (size_t j = 0; j < weights[i].size(); ++j) {
                weights[i][j] -= learningRate * gradients[i][j];
            }
        }
        for (size_t i = 0; i < biases.size(); ++i) {
            biases[i] -= learningRate * biasGradients[i];
        }
    }
    
    void reset() override {
        // SGD has no state to reset
    }
};

/**
 * @brief Momentum Optimizer
 * Maintains velocity (momentum) to accelerate convergence
 * v = beta * v + grad
 * w = w - lr * v
 * 
 * Beta (default 0.9) controls how much previous velocity is retained
 */
template<typename T>
class Momentum : public Optimizer<T> {
private:
    T beta;  // Momentum coefficient (default 0.9)
    std::vector<std::vector<T>> weightVelocity;
    std::vector<T> biasVelocity;
    bool initialized = false;

public:
    /**
     * @brief Constructor with momentum coefficient
     * @param beta Momentum coefficient (typically 0.9 or 0.95)
     */
    Momentum(T beta = T(0.9)) : beta(beta) {}
    
    void updateWeights(std::vector<std::vector<T>>& weights, 
                      const std::vector<std::vector<T>>& gradients,
                      const std::vector<T>& biasGradients,
                      std::vector<T>& biases,
                      T learningRate) override {
        // Initialize velocity on first call
        if (!initialized) {
            weightVelocity = gradients;
            biasVelocity = biasGradients;
            for (auto& row : weightVelocity) {
                for (auto& val : row) val = T(0);
            }
            for (auto& val : biasVelocity) val = T(0);
            initialized = true;
        }
        
        // Update velocities and weights
        for (size_t i = 0; i < weights.size(); ++i) {
            for (size_t j = 0; j < weights[i].size(); ++j) {
                weightVelocity[i][j] = beta * weightVelocity[i][j] + gradients[i][j];
                weights[i][j] -= learningRate * weightVelocity[i][j];
            }
        }
        for (size_t i = 0; i < biases.size(); ++i) {
            biasVelocity[i] = beta * biasVelocity[i] + biasGradients[i];
            biases[i] -= learningRate * biasVelocity[i];
        }
    }
    
    void reset() override {
        initialized = false;
        weightVelocity.clear();
        biasVelocity.clear();
    }
};

/**
 * @brief Adam Optimizer (Adaptive Moment Estimation)
 * Combines momentum with adaptive learning rates per parameter
 * m = beta1 * m + (1-beta1) * grad        [first moment - mean]
 * v = beta2 * v + (1-beta2) * grad^2     [second moment - variance]
 * m_hat = m / (1 - beta1^t)              [bias correction]
 * v_hat = v / (1 - beta2^t)
 * w = w - lr * m_hat / (sqrt(v_hat) + eps)
 * 
 * Default values: beta1=0.9, beta2=0.999, epsilon=1e-8
 */
template<typename T>
class Adam : public Optimizer<T> {
private:
    T beta1;   // Decay rate for first moment (default 0.9)
    T beta2;   // Decay rate for second moment (default 0.999)
    T epsilon; // Small constant for numerical stability (default 1e-8)
    T timestep = T(0);  // Timestep counter for bias correction
    
    std::vector<std::vector<T>> firstMoment;   // m (mean of gradients)
    std::vector<std::vector<T>> secondMoment;  // v (variance of gradients)
    std::vector<T> biasMomentFirst;
    std::vector<T> biasMomentSecond;
    bool initialized = false;

public:
    /**
     * @brief Constructor with Adam hyperparameters
     * @param beta1 Exponential decay rate for first moment (default 0.9)
     * @param beta2 Exponential decay rate for second moment (default 0.999)
     * @param epsilon Small constant for numerical stability (default 1e-8)
     */
    Adam(T beta1 = T(0.9), T beta2 = T(0.999), T epsilon = T(1e-8))
        : beta1(beta1), beta2(beta2), epsilon(epsilon) {}
    
    void updateWeights(std::vector<std::vector<T>>& weights, 
                      const std::vector<std::vector<T>>& gradients,
                      const std::vector<T>& biasGradients,
                      std::vector<T>& biases,
                      T learningRate) override {
        // Initialize moments on first call
        if (!initialized) {
            firstMoment = gradients;
            secondMoment = gradients;
            biasMomentFirst = biasGradients;
            biasMomentSecond = biasGradients;
            
            for (auto& row : firstMoment) {
                for (auto& val : row) val = T(0);
            }
            for (auto& row : secondMoment) {
                for (auto& val : row) val = T(0);
            }
            for (auto& val : biasMomentFirst) val = T(0);
            for (auto& val : biasMomentSecond) val = T(0);
            initialized = true;
        }
        
        timestep += T(1);
        T biasCorrection1 = T(1) - std::pow(static_cast<double>(beta1), static_cast<double>(timestep));
        T biasCorrection2 = T(1) - std::pow(static_cast<double>(beta2), static_cast<double>(timestep));
        
        // Update weights
        for (size_t i = 0; i < weights.size(); ++i) {
            for (size_t j = 0; j < weights[i].size(); ++j) {
                T grad = gradients[i][j];
                
                // Update biased first moment estimate
                firstMoment[i][j] = beta1 * firstMoment[i][j] + (T(1) - beta1) * grad;
                
                // Update biased second raw moment estimate
                secondMoment[i][j] = beta2 * secondMoment[i][j] + (T(1) - beta2) * grad * grad;
                
                // Compute bias-corrected first moment estimate
                T mHat = firstMoment[i][j] / biasCorrection1;
                
                // Compute bias-corrected second raw moment estimate
                T vHat = secondMoment[i][j] / biasCorrection2;
                
                // Update weights
                weights[i][j] -= learningRate * mHat / (std::sqrt(static_cast<double>(vHat)) + static_cast<double>(epsilon));
            }
        }
        
        // Update biases
        for (size_t i = 0; i < biases.size(); ++i) {
            T grad = biasGradients[i];
            biasMomentFirst[i] = beta1 * biasMomentFirst[i] + (T(1) - beta1) * grad;
            biasMomentSecond[i] = beta2 * biasMomentSecond[i] + (T(1) - beta2) * grad * grad;
            
            T mHat = biasMomentFirst[i] / biasCorrection1;
            T vHat = biasMomentSecond[i] / biasCorrection2;
            
            biases[i] -= learningRate * mHat / (std::sqrt(static_cast<double>(vHat)) + static_cast<double>(epsilon));
        }
    }
    
    void reset() override {
        timestep = T(0);
        initialized = false;
        firstMoment.clear();
        secondMoment.clear();
        biasMomentFirst.clear();
        biasMomentSecond.clear();
    }
};

/**
 * @brief RMSprop Optimizer
 * Maintains running average of squared gradients
 * v = beta * v + (1-beta) * grad^2
 * w = w - lr * grad / (sqrt(v) + eps)
 * 
 * Good middle ground between SGD and Adam
 */
template<typename T>
class RMSprop : public Optimizer<T> {
private:
    T beta;    // Decay rate (default 0.9)
    T epsilon; // Small constant for numerical stability
    std::vector<std::vector<T>> sqGradAvg;
    std::vector<T> biasSqGradAvg;
    bool initialized = false;

public:
    /**
     * @brief Constructor with RMSprop hyperparameters
     * @param beta Decay rate (default 0.9)
     * @param epsilon Small constant for numerical stability (default 1e-8)
     */
    RMSprop(T beta = T(0.9), T epsilon = T(1e-8))
        : beta(beta), epsilon(epsilon) {}
    
    void updateWeights(std::vector<std::vector<T>>& weights, 
                      const std::vector<std::vector<T>>& gradients,
                      const std::vector<T>& biasGradients,
                      std::vector<T>& biases,
                      T learningRate) override {
        if (!initialized) {
            sqGradAvg = gradients;
            biasSqGradAvg = biasGradients;
            for (auto& row : sqGradAvg) {
                for (auto& val : row) val = T(0);
            }
            for (auto& val : biasSqGradAvg) val = T(0);
            initialized = true;
        }
        
        for (size_t i = 0; i < weights.size(); ++i) {
            for (size_t j = 0; j < weights[i].size(); ++j) {
                T grad = gradients[i][j];
                sqGradAvg[i][j] = beta * sqGradAvg[i][j] + (T(1) - beta) * grad * grad;
                weights[i][j] -= learningRate * grad / (std::sqrt(static_cast<double>(sqGradAvg[i][j])) + static_cast<double>(epsilon));
            }
        }
        for (size_t i = 0; i < biases.size(); ++i) {
            T grad = biasGradients[i];
            biasSqGradAvg[i] = beta * biasSqGradAvg[i] + (T(1) - beta) * grad * grad;
            biases[i] -= learningRate * grad / (std::sqrt(static_cast<double>(biasSqGradAvg[i])) + static_cast<double>(epsilon));
        }
    }
    
    void reset() override {
        initialized = false;
        sqGradAvg.clear();
        biasSqGradAvg.clear();
    }
};
