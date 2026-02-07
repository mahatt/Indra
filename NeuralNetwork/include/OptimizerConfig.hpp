#pragma once

#include "Optimizer.hpp"
#include <memory>
#include <string>

/**
 * @brief Optimizer configuration helper for selecting optimizers
 * This class simplifies optimizer selection and provides factory methods
 */
template<typename T>
class OptimizerConfig {
public:
    enum class Type {
        SGD,
        MOMENTUM,
        ADAM,
        RMSPROP
    };
    
    /**
     * @brief Create an optimizer from a type enum
     * @param type Optimizer type to create
     * @param learningRate Base learning rate (used for reference)
     * @return Unique pointer to created optimizer
     */
    static std::unique_ptr<Optimizer<T>> create(Type type, T learningRate = T(0.001)) {
        switch (type) {
            case Type::SGD:
                return std::make_unique<SGD<T>>();
                
            case Type::MOMENTUM:
                return std::make_unique<Momentum<T>>(T(0.9));
                
            case Type::ADAM:
                return std::make_unique<Adam<T>>(T(0.9), T(0.999), T(1e-8));
                
            case Type::RMSPROP:
                return std::make_unique<RMSprop<T>>(T(0.9), T(1e-8));
                
            default:
                return std::make_unique<Adam<T>>();
        }
    }
    
    /**
     * @brief Create an optimizer from a string name
     * @param name Optimizer name: "SGD", "MOMENTUM", "ADAM", or "RMSPROP"
     * @return Unique pointer to created optimizer
     */
    static std::unique_ptr<Optimizer<T>> create(const std::string& name) {
        if (name == "SGD") {
            return create(Type::SGD);
        } else if (name == "MOMENTUM") {
            return create(Type::MOMENTUM);
        } else if (name == "ADAM") {
            return create(Type::ADAM);
        } else if (name == "RMSPROP") {
            return create(Type::RMSPROP);
        } else {
            // Default to ADAM
            return create(Type::ADAM);
        }
    }
    
    /**
     * @brief Get description of optimizer
     */
    static std::string getDescription(Type type) {
        switch (type) {
            case Type::SGD:
                return "SGD - Stochastic Gradient Descent (simple, stable)";
            case Type::MOMENTUM:
                return "MOMENTUM - SGD with momentum (faster convergence)";
            case Type::ADAM:
                return "ADAM - Adaptive Moment Estimation (recommended, modern)";
            case Type::RMSPROP:
                return "RMSPROP - Root Mean Square Propagation (good for RNNs)";
            default:
                return "UNKNOWN";
        }
    }
};
