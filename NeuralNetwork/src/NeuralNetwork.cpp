// Explicit template instantiations for commonly used types
#include "NeuralNetwork.hpp"
#include "Layer.hpp"
#include "ActivationFunction.hpp"
#include "LossFunction.hpp"
#include "WeightInitializer.hpp"

template class NeuralNetwork<float>;
template class NeuralNetwork<double>;

template class Layer<float>;
template class Layer<double>;

template class ReLU<float>;
template class ReLU<double>;

template class Sigmoid<float>;
template class Sigmoid<double>;

template class MSELoss<float>;
template class MSELoss<double>;

template class HeInitializer<float>;
template class HeInitializer<double>;

template class XavierInitializer<float>;
template class XavierInitializer<double>;

template class UniformInitializer<float>;
template class UniformInitializer<double>;
