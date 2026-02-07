#pragma once

#include <vector>
#include <memory>
#include <cmath>

/**
 * @brief Base Regularizer class for weight penalties
 * Regularization helps prevent overfitting by penalizing large weights
 */
template<typename T>
class Regularizer {
public:
    virtual ~Regularizer() = default;
    
    /**
     * @brief Compute regularization loss (penalty term)
     * @param weights All network weights
     * @return Regularization loss value
     */
    virtual T computeLoss(const std::vector<std::vector<T>>& weights) = 0;
    
    /**
     * @brief Compute regularization gradients (penalty gradient)
     * @param weights All network weights
     * @return Regularization gradients matching weight structure
     */
    virtual std::vector<std::vector<T>> computeGradients(const std::vector<std::vector<T>>& weights) = 0;
};

/**
 * @brief No Regularization (identity)
 * Returns zero loss and gradients
 */
template<typename T>
class NoRegularization : public Regularizer<T> {
public:
    T computeLoss(const std::vector<std::vector<T>>& weights) override {
        return T(0);
    }
    
    std::vector<std::vector<T>> computeGradients(const std::vector<std::vector<T>>& weights) override {
        std::vector<std::vector<T>> gradients = weights;
        for (auto& row : gradients) {
            for (auto& val : row) val = T(0);
        }
        return gradients;
    }
};

/**
 * @brief L2 Regularization (Weight Decay)
 * Loss = lambda/2 * sum(w^2)
 * Gradient = lambda * w
 * 
 * Encourages smaller weights overall, most common in practice
 */
template<typename T>
class L2Regularization : public Regularizer<T> {
private:
    T lambda;  // Regularization strength (typical: 0.0001 to 0.001)

public:
    /**
     * @brief Constructor with regularization strength
     * @param lambda Regularization coefficient (default 0.001)
     */
    L2Regularization(T lambda = T(0.001)) : lambda(lambda) {}
    
    void setLambda(T newLambda) {
        lambda = newLambda;
    }
    
    T computeLoss(const std::vector<std::vector<T>>& weights) override {
        T loss = T(0);
        for (const auto& row : weights) {
            for (const auto& w : row) {
                loss += w * w;
            }
        }
        return (lambda / T(2)) * loss;
    }
    
    std::vector<std::vector<T>> computeGradients(const std::vector<std::vector<T>>& weights) override {
        std::vector<std::vector<T>> gradients = weights;
        for (auto& row : gradients) {
            for (auto& val : row) val = lambda * val;
        }
        return gradients;
    }
};

/**
 * @brief L1 Regularization (Lasso)
 * Loss = lambda * sum(|w|)
 * Gradient = lambda * sign(w)
 * 
 * Encourages sparsity (many weights become exactly zero)
 */
template<typename T>
class L1Regularization : public Regularizer<T> {
private:
    T lambda;  // Regularization strength (typical: 0.0001 to 0.001)

public:
    /**
     * @brief Constructor with regularization strength
     * @param lambda Regularization coefficient (default 0.001)
     */
    L1Regularization(T lambda = T(0.001)) : lambda(lambda) {}
    
    void setLambda(T newLambda) {
        lambda = newLambda;
    }
    
    T computeLoss(const std::vector<std::vector<T>>& weights) override {
        T loss = T(0);
        for (const auto& row : weights) {
            for (const auto& w : row) {
                loss += std::abs(static_cast<double>(w));
            }
        }
        return lambda * loss;
    }
    
    std::vector<std::vector<T>> computeGradients(const std::vector<std::vector<T>>& weights) override {
        std::vector<std::vector<T>> gradients = weights;
        for (auto& row : gradients) {
            for (auto& val : row) {
                // sign function: -1, 0, or 1
                if (val > T(0)) val = lambda;
                else if (val < T(0)) val = -lambda;
                else val = T(0);
            }
        }
        return gradients;
    }
};

/**
 * @brief Elastic Net Regularization (L1 + L2 combination)
 * Loss = (lambda1 * sum(|w|)) + (lambda2/2 * sum(w^2))
 * Combines benefits of L1 (sparsity) and L2 (smoothness)
 */
template<typename T>
class ElasticNet : public Regularizer<T> {
private:
    T lambda1;  // L1 regularization strength
    T lambda2;  // L2 regularization strength

public:
    /**
     * @brief Constructor with both regularization strengths
     * @param lambda1 L1 coefficient (default 0.0005)
     * @param lambda2 L2 coefficient (default 0.0005)
     */
    ElasticNet(T lambda1 = T(0.0005), T lambda2 = T(0.0005))
        : lambda1(lambda1), lambda2(lambda2) {}
    
    void setLambda1(T newLambda1) { lambda1 = newLambda1; }
    void setLambda2(T newLambda2) { lambda2 = newLambda2; }
    
    T computeLoss(const std::vector<std::vector<T>>& weights) override {
        T l1Loss = T(0), l2Loss = T(0);
        for (const auto& row : weights) {
            for (const auto& w : row) {
                l1Loss += std::abs(static_cast<double>(w));
                l2Loss += w * w;
            }
        }
        return (lambda1 * l1Loss) + ((lambda2 / T(2)) * l2Loss);
    }
    
    std::vector<std::vector<T>> computeGradients(const std::vector<std::vector<T>>& weights) override {
        std::vector<std::vector<T>> gradients = weights;
        for (auto& row : gradients) {
            for (auto& val : row) {
                T l1Term = T(0);
                if (val > T(0)) l1Term = lambda1;
                else if (val < T(0)) l1Term = -lambda1;
                
                T l2Term = lambda2 * val;
                val = l1Term + l2Term;
            }
        }
        return gradients;
    }
};
