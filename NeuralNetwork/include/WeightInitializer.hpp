#pragma once

#include <vector>
#include <random>
#include <cmath>

/**
 * @brief Base template class for weight initialization strategies
 * 
 * This abstract base class defines the interface for weight and bias initialization
 * in neural network layers. Different initialization strategies can be implemented
 * to optimize training for different activation functions and network architectures.
 * 
 * @tparam T The numeric type for weights and biases (e.g., float, double)
 * 
 * @note Initialization strategy choice significantly impacts network convergence:
 *       - Poor initialization can lead to vanishing/exploding gradients
 *       - Different activation functions benefit from different strategies
 */
template<typename T>
class WeightInitializer {
public:
    virtual ~WeightInitializer() = default;
    
    /**
     * @brief Initialize weights matrix for a layer
     * 
     * Creates a matrix of weights with dimensions [outputSize x inputSize],
     * initialized according to the specific strategy implemented by subclasses.
     * 
     * @param outputSize Number of neurons in the output layer
     * @param inputSize Number of neurons in the input layer
     * @return A 2D vector of initialized weights with shape [outputSize][inputSize]
     * 
     * @note The weights are returned in row-major order where each row corresponds
     *       to one output neuron and each column corresponds to one input
     */
    virtual std::vector<std::vector<T>> initializeWeights(int outputSize, int inputSize) = 0;
    
    /**
     * @brief Initialize biases vector for a layer
     * 
     * Creates a vector of biases with size equal to outputSize,
     * initialized according to the specific strategy implemented by subclasses.
     * 
     * @param outputSize Number of neurons in the output layer (size of bias vector)
     * @return A vector of initialized biases with size [outputSize]
     * 
     * @note Most strategies initialize biases to zero, though some advanced
     *       techniques may initialize them differently
     */
    virtual std::vector<T> initializeBiases(int outputSize) = 0;
};

/**
 * @brief He Initialization strategy for ReLU-based networks
 * 
 * He initialization (also called Kaiming initialization) is optimal for networks
 * using ReLU and similar activation functions. It initializes weights from a normal
 * distribution with variance 2/fan_in, where fan_in is the number of input neurons.
 * 
 * This strategy helps maintain consistent signal magnitude across layers during
 * forward and backward propagation, preventing vanishing/exploding gradients.
 * 
 * @tparam T The numeric type for weights and biases (float, double, etc.)
 * 
 * @details
 * Mathematical basis:
 * - Variance = 2 / fan_in
 * - Standard Deviation = sqrt(2 / fan_in)
 * - Weights are drawn from N(0, stddev)
 * 
 * @see https://arxiv.org/abs/1502.01852 "Delving Deep into Rectifiers"
 * 
 * @example
 * @code
 * HeInitializer<double> he_init;
 * auto weights = he_init.initializeWeights(4, 2);  // 4 outputs, 2 inputs
 * auto biases = he_init.initializeBiases(4);       // 4 bias values
 * @endcode
 */
template<typename T>
class HeInitializer : public WeightInitializer<T> {
public:
    /**
     * @brief Initialize weights using He initialization
     * 
     * @param outputSize Number of output neurons
     * @param inputSize Number of input neurons (fan_in)
     * @return Matrix of weights initialized from N(0, sqrt(2/inputSize))
     * 
     * @note Computation: variance = 2 / inputSize
     */
    std::vector<std::vector<T>> initializeWeights(int outputSize, int inputSize) override {
        std::vector<std::vector<T>> weights(outputSize, std::vector<T>(inputSize));
        
        std::random_device rd;
        std::mt19937 gen(rd());
        
        // He initialization: variance = 2 / fan_in
        T stddev = std::sqrt(T(2.0) / inputSize);
        std::normal_distribution<double> dis(0.0, static_cast<double>(stddev));
        
        for (int i = 0; i < outputSize; ++i) {
            for (int j = 0; j < inputSize; ++j) {
                weights[i][j] = T(dis(gen));
            }
        }
        
        return weights;
    }
    
    /**
     * @brief Initialize biases to zero
     * 
     * @param outputSize Number of output neurons
     * @return Vector of zeros with size [outputSize]
     */
    std::vector<T> initializeBiases(int outputSize) override {
        return std::vector<T>(outputSize, T(0));
    }
};

/**
 * @brief Xavier/Glorot Initialization strategy for sigmoid/tanh networks
 * 
 * Xavier initialization (also called Glorot initialization) is optimal for networks
 * using sigmoid, tanh, or other S-shaped activation functions. It initializes weights
 * from a normal distribution with variance 1/(fan_in + fan_out), where fan_in is the
 * number of input neurons and fan_out is the number of output neurons.
 * 
 * This strategy maintains consistent activation variance across layers, preventing
 * information loss in deep networks with smooth activation functions.
 * 
 * @tparam T The numeric type for weights and biases (float, double, etc.)
 * 
 * @details
 * Mathematical basis:
 * - Variance = 1 / (fan_in + fan_out)
 * - Standard Deviation = sqrt(1 / (fan_in + fan_out))
 * - Weights are drawn from N(0, stddev)
 * 
 * @see https://proceedings.mlr.press/v9/glorot10a.html "Understanding the difficulty of training deep feedforward networks"
 * 
 * @example
 * @code
 * XavierInitializer<double> xavier_init(1);  // fan_out = 1 (output layer)
 * auto weights = xavier_init.initializeWeights(4, 2);  // 4 inputs -> 1 output
 * auto biases = xavier_init.initializeBiases(1);       // 1 bias value
 * @endcode
 */
template<typename T>
class XavierInitializer : public WeightInitializer<T> {
private:
    int fanOut;  ///< Number of output neurons (fan_out)
    
public:
    /**
     * @brief Construct Xavier initializer with specified fan_out
     * 
     * @param fanOut The number of neurons in the output layer. This is necessary
     *        for computing the appropriate variance for this initialization layer.
     *        For example, if initializing for a layer with 4 output neurons,
     *        pass fanOut = 4.
     * 
     * @note This parameter is typically the outputSize of the layer being initialized
     */
    XavierInitializer(int fanOut) : fanOut(fanOut) {}
    
    /**
     * @brief Initialize weights using Xavier/Glorot initialization
     * 
     * @param outputSize Number of output neurons (fan_out for this layer)
     * @param inputSize Number of input neurons (fan_in for this layer)
     * @return Matrix of weights initialized from N(0, sqrt(1/(fan_in + fan_out)))
     * 
     * @note Computation: variance = 1 / (inputSize + fanOut)
     *       Uses the fanOut provided during construction, not the outputSize parameter
     */
    std::vector<std::vector<T>> initializeWeights(int outputSize, int inputSize) override {
        std::vector<std::vector<T>> weights(outputSize, std::vector<T>(inputSize));
        
        std::random_device rd;
        std::mt19937 gen(rd());
        
        // Xavier initialization: variance = 1 / (fan_in + fan_out)
        T stddev = std::sqrt(T(1.0) / (inputSize + fanOut));
        std::normal_distribution<double> dis(0.0, static_cast<double>(stddev));
        
        for (int i = 0; i < outputSize; ++i) {
            for (int j = 0; j < inputSize; ++j) {
                weights[i][j] = T(dis(gen));
            }
        }
        
        return weights;
    }
    
    /**
     * @brief Initialize biases to zero
     * 
     * @param outputSize Number of output neurons
     * @return Vector of zeros with size [outputSize]
     */
    std::vector<T> initializeBiases(int outputSize) override {
        return std::vector<T>(outputSize, T(0));
    }
};

/**
 * @brief Uniform Initialization strategy for simple/controlled initialization
 * 
 * Uniform initialization draws weights from a uniform distribution between
 * -range and +range. This is a simple, deterministic initialization strategy
 * that can be useful for experimentation or when specific initialization bounds
 * are required.
 * 
 * @tparam T The numeric type for weights and biases (float, double, etc.)
 * 
 * @details
 * Characteristics:
 * - Weights are uniformly distributed in [-range, +range]
 * - Variance = range² / 3
 * - Less sophisticated than He or Xavier but good for debugging
 * - Allows fine-tuned control over weight magnitude
 * 
 * @example
 * @code
 * UniformInitializer<double> uniform_init(0.1);  // range = ±0.1
 * auto weights = uniform_init.initializeWeights(4, 2);
 * auto biases = uniform_init.initializeBiases(4);
 * @endcode
 */
template<typename T>
class UniformInitializer : public WeightInitializer<T> {
private:
    T range;  ///< The range for uniform distribution: [-range, +range]
    
public:
    /**
     * @brief Construct uniform initializer with specified range
     * 
     * @param range The maximum absolute value for weight initialization.
     *        All weights will be uniformly distributed in [-range, +range].
     *        Default value is 0.1, suitable for most small networks.
     * 
     * @note Typical values: 0.01 to 0.1 for most applications
     *       Smaller values = more conservative initialization (safer but slower training)
     *       Larger values = more aggressive initialization (faster but may diverge)
     */
    UniformInitializer(T range = T(0.1)) : range(range) {}
    
    /**
     * @brief Initialize weights using uniform distribution
     * 
     * @param outputSize Number of output neurons
     * @param inputSize Number of input neurons
     * @return Matrix of weights uniformly distributed in [-range, +range]
     * 
     * @note Each weight is independently sampled from U(-range, +range)
     */
    std::vector<std::vector<T>> initializeWeights(int outputSize, int inputSize) override {
        std::vector<std::vector<T>> weights(outputSize, std::vector<T>(inputSize));
        
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_real_distribution<double> dis(-static_cast<double>(range), static_cast<double>(range));
        
        for (int i = 0; i < outputSize; ++i) {
            for (int j = 0; j < inputSize; ++j) {
                weights[i][j] = T(dis(gen));
            }
        }
        
        return weights;
    }
    
    /**
     * @brief Initialize biases to zero
     * 
     * @param outputSize Number of output neurons
     * @return Vector of zeros with size [outputSize]
     */
    std::vector<T> initializeBiases(int outputSize) override {
        return std::vector<T>(outputSize, T(0));
    }
};
