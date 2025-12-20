# DIY Neural Network in C++

A simple, educational neural network implementation in C++ with training and inference examples.

## Features

- **Modular Architecture**: Layer-based neural network design
- **Multiple Activation Functions**: ReLU and Sigmoid implementations
- **Loss Functions**: Mean Squared Error (MSE) loss
- **Backpropagation**: Full backpropagation training algorithm
- **Two Examples**: XOR training and house price prediction inference

## Project Structure

```
DIY_NeuralNetwork/
├── include/
│   └── NeuralNetwork.hpp    # Header file with all class definitions
├── src/
│   └── NeuralNetwork.cpp    # Implementation of neural network
├── examples/
│   ├── train_xor.cpp        # Example: Training XOR function
│   └── inference_house_price.cpp  # Example: House price prediction
├── CMakeLists.txt           # Build configuration
└── README.md                # This file
```

## Building the Project

### Prerequisites
- C++17 or later compiler
- CMake 3.10 or later

### On Windows (PowerShell)

```powershell
# Create build directory
mkdir build
cd build

# Generate build files
cmake ..

# Build the project
cmake --build . --config Release

# Run examples
.\Release\train_xor.exe
.\Release\inference_house_price.exe
```

### On Linux/macOS

```bash
# Create build directory
mkdir build
cd build

# Generate build files
cmake ..

# Build the project
cmake --build . --config Release

# Run examples
./train_xor
./inference_house_price
```

## Examples

### 1. XOR Training (`train_xor.cpp`)

This example trains a neural network to learn the XOR (exclusive OR) function, which is a classic non-linear problem.

**Network Architecture:**
- Input: 2 nodes
- Hidden: 4 nodes with ReLU activation
- Output: 1 node with Sigmoid activation

**What it demonstrates:**
- Creating a neural network
- Adding layers with different activation functions
- Training the network on labeled data
- Making predictions

### 2. House Price Prediction (`inference_house_price.cpp`)

This example trains a network to predict normalized house prices based on size and number of bedrooms.

**Network Architecture:**
- Input: 2 nodes (size, bedrooms)
- Hidden 1: 8 nodes with ReLU
- Hidden 2: 4 nodes with ReLU
- Output: 1 node with Sigmoid (price)

**What it demonstrates:**
- Multi-layer network architecture
- Training on multiple features
- Inference on new data
- Practical prediction scenario

## Usage Example

```cpp
#include "NeuralNetwork.hpp"

int main() {
    // Create network with learning rate 0.1
    NeuralNetwork nn(0.1);
    
    // Add layers: inputSize -> outputSize, activation function
    nn.addLayer(2, 4, new ReLU());
    nn.addLayer(4, 1, new Sigmoid());
    
    // Define training data and labels
    std::vector<std::vector<double>> trainingData = {
        {0.0, 0.0}, {0.0, 1.0}, {1.0, 0.0}, {1.0, 1.0}
    };
    
    std::vector<std::vector<double>> labels = {
        {0.0}, {1.0}, {1.0}, {0.0}
    };
    
    // Train for 1000 epochs
    nn.train(trainingData, labels, 1000);
    
    // Make predictions
    std::vector<double> input = {0.5, 0.5};
    std::vector<double> output = nn.predict(input);
    
    return 0;
}
```

## API Reference

### NeuralNetwork Class

#### Constructor
```cpp
NeuralNetwork(double learningRate = 0.01);
```

#### Methods
- `addLayer(inputSize, outputSize, activation)` - Add a new layer to the network
- `train(trainingData, labels, epochs)` - Train the network on data
- `predict(input)` - Make a prediction on new input
- `forward(input)` - Forward pass through the network
- `calculateLoss(output, target)` - Calculate MSE loss
- `setLearningRate(lr)` - Update the learning rate

### Activation Functions

#### ReLU
- Formula: f(x) = max(0, x)
- Best for: Hidden layers

#### Sigmoid
- Formula: f(x) = 1 / (1 + e^(-x))
- Best for: Output layers (binary classification)

## Implementation Details

### Training Process
1. **Forward Pass**: Input flows through each layer
2. **Loss Calculation**: Compare output with target using MSE
3. **Backward Pass**: Calculate gradients using chain rule
4. **Weight Update**: Update weights and biases using gradient descent

### Weight Initialization
- Uses normal distribution with variance = 2/inputSize (He initialization)
- Helps prevent vanishing/exploding gradients

### Learning Rate
- Controls update magnitude in each iteration
- Start with 0.01-0.1 for most problems
- Smaller values = slower but more stable training

## Future Enhancements

- [ ] Add more activation functions (Tanh, ELU)
- [ ] Add more loss functions (Cross-entropy, MAE)
- [ ] Add regularization (L1, L2)
- [ ] Add batch processing
- [ ] Add model serialization (save/load weights)
- [ ] Add momentum optimization

## Educational Purpose

This implementation prioritizes clarity and educational value over performance. For production use, consider libraries like:
- PyTorch (Python)
- TensorFlow (Python/C++)
- ONNX Runtime (C++)

## License

Free to use for educational purposes.

## Notes

- Network weights are initialized randomly, so results may vary slightly between runs
- The examples use normalized data (0-1 range) for better training
- Learning rate may need adjustment based on your specific problem
- Increase epochs if training loss is still decreasing at the end
