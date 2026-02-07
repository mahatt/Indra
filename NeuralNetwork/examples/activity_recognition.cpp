#include "NeuralNetwork.hpp"
#include "WeightInitializer.hpp"
#include "Optimizer.hpp"
#include "OptimizerConfig.hpp"
#include "csv_reader.hpp"
#include <iostream>
#include <vector>
#include <memory>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include <random>

// ============================================================================
// OPTIMIZER SELECTION MACROS
// ============================================================================
// Select one of the following optimizers by uncommenting:
// - OPTIMIZER_SGD: Basic stochastic gradient descent
// - OPTIMIZER_MOMENTUM: SGD with momentum (faster convergence)
// - OPTIMIZER_ADAM: Adaptive moment estimation (recommended)
// - OPTIMIZER_RMSPROP: Root mean square propagation (good for RNNs)
// ============================================================================

#define OPTIMIZER_ADAM
// #define OPTIMIZER_MOMENTUM
// #define OPTIMIZER_SGD
// #define OPTIMIZER_RMSPROP

// Learning rate configuration
#define LEARNING_RATE 0.001

// Number of training epochs
#define NUM_EPOCHS 200

/**
 * @brief Create optimizer based on macro selection
 * @return Optimizer type enum
 */
OptimizerConfig<double>::Type getOptimizerType() {
#ifdef OPTIMIZER_SGD
    return OptimizerConfig<double>::Type::SGD;
    
#elif defined(OPTIMIZER_MOMENTUM)
    return OptimizerConfig<double>::Type::MOMENTUM;
    
#elif defined(OPTIMIZER_ADAM)
    return OptimizerConfig<double>::Type::ADAM;
    
#elif defined(OPTIMIZER_RMSPROP)
    return OptimizerConfig<double>::Type::RMSPROP;
    
#else
    // Default to Adam if no optimizer is specified
    return OptimizerConfig<double>::Type::ADAM;
#endif
}

/**
 * @brief Human Activity Recognition using Mobile Phone IMU Sensors
 * 
 * This example trains a neural network to classify human activities based on
 * accelerometer and gyroscope sensor data from mobile phones.
 * 
 * Dataset structure:
 * - Row 1: Column names (accX, accY, accZ, gyroX, gyroY, gyroZ, timestamp, Activity)
 * - Row 2: Data types
 * - Row 3+: Sensor readings and activity labels
 * 
 * Network architecture:
 * - Input layer: 6 neurons (accX, accY, accZ, gyroX, gyroY, gyroZ)
 * - Hidden layer 1: 32 neurons with ReLU activation
 * - Hidden layer 2: 16 neurons with ReLU activation
 * - Output layer: 2 neurons with Sigmoid activation (Walking=1, Standing=0)
 * 
 * Activities:
 * - 1: Walking
 * - 0: Standing (Stop)
 */

// Normalize data to [0, 1] range
std::vector<std::vector<double>> normalizeData(const std::vector<std::vector<double>>& data) {
    std::vector<std::vector<double>> normalized = data;
    
    if (data.empty() || data[0].empty()) {
        return normalized;
    }
    
    int numFeatures = data[0].size();
    
    // Find min and max for each feature
    std::vector<double> minVals(numFeatures, 1e9);
    std::vector<double> maxVals(numFeatures, -1e9);
    
    for (const auto& row : data) {
        for (int i = 0; i < numFeatures; ++i) {
            minVals[i] = std::min(minVals[i], row[i]);
            maxVals[i] = std::max(maxVals[i], row[i]);
        }
    }
    
    // Normalize each value
    for (auto& row : normalized) {
        for (int i = 0; i < numFeatures; ++i) {
            double range = maxVals[i] - minVals[i];
            if (range > 1e-6) {
                row[i] = (row[i] - minVals[i]) / range;
            } else {
                row[i] = 0.5;
            }
        }
    }
    
    return normalized;
}

// Convert activity labels to one-hot encoding
// Activity 1 (Walking) -> [0, 1]
// Activity 0 (Standing) -> [1, 0]
std::vector<std::vector<double>> convertLabelsToOneHot(const std::vector<int>& labels) {
    std::vector<std::vector<double>> oneHot;
    
    for (int label : labels) {
        if (label == 1) {
            oneHot.push_back({0.0, 1.0}); // Walking
        } else {
            oneHot.push_back({1.0, 0.0}); // Standing
        }
    }
    
    return oneHot;
}

// Get predicted activity (argmax of output)
int getPredictedActivity(const std::vector<double>& output) {
    return output[1] > output[0] ? 1 : 0;
}

int main() {
    std::cout << "=== Human Activity Recognition using Mobile Phone IMU ===" << std::endl;
    std::cout << "Activities: Walking (1) and Standing (0)" << std::endl << std::endl;

    try {
        // Read CSV file
        std::cout << "Loading dataset..." << std::endl;
        CSVReader reader("data/accelerometer_gyro_mobile_phone_dataset.csv");
        
        reader.printSchema();
        std::cout << std::endl;
        
        // Extract sensor data (first 6 columns: accX, accY, accZ, gyroX, gyroY, gyroZ)
        std::vector<std::vector<double>> sensorData;
        for (const auto& row : reader.getData()) {
            std::vector<double> features;
            for (int i = 0; i < 6; ++i) {
                try {
                    features.push_back(std::stod(row[i]));
                } catch (...) {
                    features.push_back(0.0);
                }
            }
            sensorData.push_back(features);
        }
        
        // Extract activity labels (last column)
        std::vector<int> activityLabels;
        for (const auto& row : reader.getData()) {
            try {
                int activity = std::stoi(row[7]); // Last column is Activity
                activityLabels.push_back(activity);
            } catch (...) {
                activityLabels.push_back(0);
            }
        }
        
        std::cout << "Loaded " << sensorData.size() << " sensor readings" << std::endl;
        
        // Count activities
        int walkingCount = 0, standingCount = 0;
        for (int activity : activityLabels) {
            if (activity == 1) walkingCount++;
            else standingCount++;
        }
        std::cout << "  - Walking: " << walkingCount << std::endl;
        std::cout << "  - Standing: " << standingCount << std::endl << std::endl;
        
        // Normalize sensor data
        std::cout << "Normalizing sensor data..." << std::endl;
        auto normalizedData = normalizeData(sensorData);
        
        // Convert labels to one-hot encoding
        auto oneHotLabels = convertLabelsToOneHot(activityLabels);
        
        // Split data into training and testing (80/20 split)
        std::vector<size_t> indices(normalizedData.size());
        std::iota(indices.begin(), indices.end(), 0);
        
        // Shuffle indices for random split
        std::random_device rd;
        std::mt19937 gen(rd());
        std::shuffle(indices.begin(), indices.end(), gen);
        
        size_t trainSize = normalizedData.size() * 0.8;
        
        std::vector<std::vector<double>> trainData, testData;
        std::vector<std::vector<double>> trainLabels, testLabels;
        
        for (size_t i = 0; i < normalizedData.size(); ++i) {
            if (i < trainSize) {
                trainData.push_back(normalizedData[indices[i]]);
                trainLabels.push_back(oneHotLabels[indices[i]]);
            } else {
                testData.push_back(normalizedData[indices[i]]);
                testLabels.push_back(oneHotLabels[indices[i]]);
            }
        }
        
        std::cout << "Training set: " << trainData.size() << " samples" << std::endl;
        std::cout << "Testing set: " << testData.size() << " samples" << std::endl << std::endl;
        
        // Create and train neural network
        std::cout << "Creating neural network..." << std::endl;
        NeuralNetwork<double> nn(LEARNING_RATE);
        
        // Create optimizer based on macro selection
        auto optimizerType = getOptimizerType();
        std::cout << "\nOptimizer Configuration:" << std::endl;
        std::cout << "  " << OptimizerConfig<double>::getDescription(optimizerType) << std::endl;
        std::cout << "  Learning rate: " << LEARNING_RATE << std::endl;
        auto optimizer = OptimizerConfig<double>::create(optimizerType, LEARNING_RATE);
        std::cout << std::endl;
        
        // Build network: 6 -> 32 -> 16 -> 2
        nn.addLayer(6, 32,
                    std::make_unique<ReLU<double>>(),
                    std::make_unique<HeInitializer<double>>());
        
        nn.addLayer(32, 16,
                    std::make_unique<ReLU<double>>(),
                    std::make_unique<HeInitializer<double>>());
        
        nn.addLayer(16, 2,
                    std::make_unique<Sigmoid<double>>(),
                    std::make_unique<HeInitializer<double>>());
        
        std::cout << "Network architecture: 6 -> 32 -> 16 -> 2" << std::endl << std::endl;
        
        // Train the network
        std::cout << "Training for " << NUM_EPOCHS << " epochs..." << std::endl;
        nn.train(trainData, trainLabels, NUM_EPOCHS);
        
        // Evaluate on training set
        std::cout << "\n=== Training Complete ===" << std::endl;
        std::cout << "\nEvaluating on training set:" << std::endl;
        std::cout << "----------------------------" << std::endl;
        
        int trainCorrect = 0;
        std::vector<std::vector<int>> trainConfusion(2, std::vector<int>(2, 0));
        
        for (size_t i = 0; i < trainData.size(); ++i) {
            auto prediction = nn.predict(trainData[i]);
            int predictedActivity = getPredictedActivity(prediction);
            int trueActivity = trainLabels[i][1] > 0.5 ? 1 : 0;
            
            trainConfusion[trueActivity][predictedActivity]++;
            if (predictedActivity == trueActivity) {
                trainCorrect++;
            }
        }
        
        double trainAccuracy = (double)trainCorrect / trainData.size() * 100.0;
        std::cout << "Training Accuracy: " << std::fixed << std::setprecision(2)
                  << trainAccuracy << "%" << std::endl;
        
        // Evaluate on test set
        std::cout << "\nEvaluating on test set:" << std::endl;
        std::cout << "----------------------" << std::endl;
        
        int testCorrect = 0;
        std::vector<std::vector<int>> testConfusion(2, std::vector<int>(2, 0));
        
        for (size_t i = 0; i < testData.size(); ++i) {
            auto prediction = nn.predict(testData[i]);
            int predictedActivity = getPredictedActivity(prediction);
            int trueActivity = testLabels[i][1] > 0.5 ? 1 : 0;
            
            testConfusion[trueActivity][predictedActivity]++;
            if (predictedActivity == trueActivity) {
                testCorrect++;
            }
        }
        
        double testAccuracy = (double)testCorrect / testData.size() * 100.0;
        std::cout << "Test Accuracy: " << std::fixed << std::setprecision(2)
                  << testAccuracy << "%" << std::endl;
        
        // Print confusion matrices
        std::cout << "\nTraining Confusion Matrix:" << std::endl;
        std::cout << "                Predicted Standing  Predicted Walking" << std::endl;
        std::cout << "True Standing   " << std::setw(6) << trainConfusion[0][0]
                  << "              " << std::setw(6) << trainConfusion[0][1] << std::endl;
        std::cout << "True Walking    " << std::setw(6) << trainConfusion[1][0]
                  << "              " << std::setw(6) << trainConfusion[1][1] << std::endl;
        
        std::cout << "\nTest Confusion Matrix:" << std::endl;
        std::cout << "                Predicted Standing  Predicted Walking" << std::endl;
        std::cout << "True Standing   " << std::setw(6) << testConfusion[0][0]
                  << "              " << std::setw(6) << testConfusion[0][1] << std::endl;
        std::cout << "True Walking    " << std::setw(6) << testConfusion[1][0]
                  << "              " << std::setw(6) << testConfusion[1][1] << std::endl;
        
        // Sample predictions
        std::cout << "\nSample Predictions:" << std::endl;
        std::cout << "-------------------" << std::endl;
        for (size_t i = 0; i < std::min(size_t(5), testData.size()); ++i) {
            auto prediction = nn.predict(testData[i]);
            int predictedActivity = getPredictedActivity(prediction);
            int trueActivity = testLabels[i][1] > 0.5 ? 1 : 0;
            
            std::string activityNames[] = {"Standing", "Walking"};
            std::cout << "Sample " << (i + 1) << ": True=" << activityNames[trueActivity]
                      << " | Predicted=" << activityNames[predictedActivity]
                      << " | Confidence: " << std::fixed << std::setprecision(3)
                      << prediction[predictedActivity] << std::endl;
        }
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return 1;
    }
    
    return 0;
}
