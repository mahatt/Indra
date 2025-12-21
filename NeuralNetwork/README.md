# Neural Network in C++

Top NN.

## Building the Project

### Prerequisites
- C++17 or later compiler
- CMake 3.10 or later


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
./scripts/getdata.sh ; ./activity_recognition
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
### 3. Activity Recognition (`activity_recognition.cpp`)

This example trains a network to classify human activities based on sensor data.

**Network Architecture:**
- Input: 6 nodes (accelerometer x, y, z; gyroscope x, y, z)
- Hidden 1: 16 nodes with ReLU
- Hidden 2: 8 nodes with ReLU
- Output: 4 nodes with Sigmoid (walking, running, sitting, standing)

**What it demonstrates:**
- Multi-class classification
- Handling sensor input data
- Real-world activity classification
- Model evaluation on test data


### Activation Functions

#### ReLU
- Formula: f(x) = max(0, x)
- Best for: Hidden layers
- Use case: Prevents vanishing gradient problem
- Cons: Dead ReLU problem (neurons outputting zero)
- Variant: Leaky ReLU adds small negative slope
#### Sigmoid
- Formula: f(x) = 1 / (1 + e^(-x))
- Best for: Output layers (binary classification)
- Why: Maps output to (0,1) range, suitable for probability representation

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

