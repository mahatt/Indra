#include "NeuralNetwork.hpp"
#include "WeightInitializer.hpp"
#include <iostream>
#include <vector>
#include <memory>
#include <cmath>
#include <random>
#include <iomanip>

/**
 * @brief Iris Flower Classification Example
 * 
 * This example demonstrates training a neural network to classify iris flowers
 * into three species based on four measurements.
 * 
 * Network architecture:
 * - Input layer: 4 neurons (sepal length, sepal width, petal length, petal width)
 * - Hidden layer 1: 16 neurons with ReLU activation
 * - Hidden layer 2: 8 neurons with ReLU activation
 * - Output layer: 3 neurons with Sigmoid activation (one per class)
 * 
 * Dataset:
 * - 150 samples (50 per species)
 * - 3 classes: Setosa, Versicolor, Virginica
 * - Features normalized to [0, 1] range
 */

// Generate synthetic Iris-like data
void generateIrisData(std::vector<std::vector<double>>& data, 
                      std::vector<std::vector<double>>& labels,
                      int samplesPerClass = 50) {
    std::random_device rd;
    std::mt19937 gen(rd());
    
    // Class 0: Setosa
    std::normal_distribution<> sepal_len_0(5.0, 0.35);
    std::normal_distribution<> sepal_wid_0(3.4, 0.38);
    std::normal_distribution<> petal_len_0(1.5, 0.17);
    std::normal_distribution<> petal_wid_0(0.3, 0.1);
    
    // Class 1: Versicolor
    std::normal_distribution<> sepal_len_1(5.9, 0.5);
    std::normal_distribution<> sepal_wid_1(2.8, 0.3);
    std::normal_distribution<> petal_len_1(4.3, 0.7);
    std::normal_distribution<> petal_wid_1(1.3, 0.2);
    
    // Class 2: Virginica
    std::normal_distribution<> sepal_len_2(6.6, 0.6);
    std::normal_distribution<> sepal_wid_2(3.0, 0.3);
    std::normal_distribution<> petal_len_2(5.6, 0.6);
    std::normal_distribution<> petal_wid_2(2.0, 0.3);
    
    // Generate Setosa samples
    for (int i = 0; i < samplesPerClass; ++i) {
        std::vector<double> sample = {
            sepal_len_0(gen) / 8.0,
            sepal_wid_0(gen) / 4.5,
            petal_len_0(gen) / 7.0,
            petal_wid_0(gen) / 2.5
        };
        // Clamp values to [0, 1]
        for (auto& val : sample) {
            val = std::max(0.0, std::min(1.0, val));
        }
        data.push_back(sample);
        labels.push_back({1.0, 0.0, 0.0}); // Class 0: Setosa
    }
    
    // Generate Versicolor samples
    for (int i = 0; i < samplesPerClass; ++i) {
        std::vector<double> sample = {
            sepal_len_1(gen) / 8.0,
            sepal_wid_1(gen) / 4.5,
            petal_len_1(gen) / 7.0,
            petal_wid_1(gen) / 2.5
        };
        for (auto& val : sample) {
            val = std::max(0.0, std::min(1.0, val));
        }
        data.push_back(sample);
        labels.push_back({0.0, 1.0, 0.0}); // Class 1: Versicolor
    }
    
    // Generate Virginica samples
    for (int i = 0; i < samplesPerClass; ++i) {
        std::vector<double> sample = {
            sepal_len_2(gen) / 8.0,
            sepal_wid_2(gen) / 4.5,
            petal_len_2(gen) / 7.0,
            petal_wid_2(gen) / 2.5
        };
        for (auto& val : sample) {
            val = std::max(0.0, std::min(1.0, val));
        }
        data.push_back(sample);
        labels.push_back({0.0, 0.0, 1.0}); // Class 2: Virginica
    }
}

// Get the predicted class (argmax of output)
int getPredictedClass(const std::vector<double>& output) {
    int maxIdx = 0;
    double maxVal = output[0];
    for (size_t i = 1; i < output.size(); ++i) {
        if (output[i] > maxVal) {
            maxVal = output[i];
            maxIdx = i;
        }
    }
    return maxIdx;
}

// Get the true class
int getTrueClass(const std::vector<double>& label) {
    for (size_t i = 0; i < label.size(); ++i) {
        if (label[i] > 0.5) return i;
    }
    return 0;
}

int main() {
    std::cout << "=== Iris Flower Classification (using double) ===" << std::endl;
    std::cout << "Training a network to classify iris flowers" << std::endl << std::endl;

    // Generate training data
    std::vector<std::vector<double>> trainingData;
    std::vector<std::vector<double>> labels;
    generateIrisData(trainingData, labels, 50);

    std::cout << "Generated " << trainingData.size() << " training samples" << std::endl;
    std::cout << "  - 50 Setosa samples" << std::endl;
    std::cout << "  - 50 Versicolor samples" << std::endl;
    std::cout << "  - 50 Virginica samples" << std::endl << std::endl;

    // Create neural network using double precision
    NeuralNetwork<double> nn(0.01); // learning rate = 0.01

    // Build network architecture: 4 -> 16 -> 8 -> 3
    nn.addLayer(4, 16, 
                std::make_unique<ReLU<double>>(), 
                std::make_unique<HeInitializer<double>>());
    
    nn.addLayer(16, 8, 
                std::make_unique<ReLU<double>>(), 
                std::make_unique<HeInitializer<double>>());
    
    nn.addLayer(8, 3, 
                std::make_unique<Sigmoid<double>>(), 
                std::make_unique<HeInitializer<double>>());

    // Train the network
    std::cout << "Training for 5000 epochs..." << std::endl;
    nn.train(trainingData, labels, 5000);

    // Test the network
    std::cout << "\n=== Training Complete ===" << std::endl;
    std::cout << "\nTesting predictions on training set:" << std::endl;
    std::cout << "------------------------------------" << std::endl;

    // Confusion matrix
    std::vector<std::vector<int>> confusionMatrix(3, std::vector<int>(3, 0));
    int correctPredictions = 0;

    for (size_t i = 0; i < trainingData.size(); ++i) {
        std::vector<double> prediction = nn.predict(trainingData[i]);
        int predictedClass = getPredictedClass(prediction);
        int trueClass = getTrueClass(labels[i]);
        
        confusionMatrix[trueClass][predictedClass]++;
        
        if (predictedClass == trueClass) {
            correctPredictions++;
        }

        // Print sample predictions for first few from each class
        if (i < 3 || (i >= 50 && i < 53) || (i >= 100 && i < 103)) {
            std::string classNames[] = {"Setosa", "Versicolor", "Virginica"};
            std::cout << classNames[trueClass] << " -> Predicted: " << classNames[predictedClass];
            std::cout << " (Confidence: " << std::fixed << std::setprecision(3) 
                      << prediction[predictedClass] << ")" << std::endl;
        }
    }

    // Calculate accuracy
    double accuracy = (double)correctPredictions / trainingData.size() * 100.0;
    std::cout << "\nAccuracy: " << std::fixed << std::setprecision(2) 
              << accuracy << "% (" << correctPredictions << "/" << trainingData.size() << ")" << std::endl;

    // Print confusion matrix
    std::cout << "\nConfusion Matrix:" << std::endl;
    std::cout << "                 Setosa  Versicolor  Virginica" << std::endl;
    std::string classNames[] = {"Setosa     ", "Versicolor", "Virginica  "};
    for (int i = 0; i < 3; ++i) {
        std::cout << classNames[i] << "  ";
        for (int j = 0; j < 3; ++j) {
            std::cout << std::setw(6) << confusionMatrix[i][j] << "     ";
        }
        std::cout << std::endl;
    }

    return 0;
}
