#pragma once

#include <vector>
#include <string>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <iostream>
#include <algorithm>

/**
 * @brief Advanced CSV Reader with Schema Support
 * 
 * Reads a CSV file with the following structure:
 * - Row 1: Column names (headers)
 * - Row 2: Data types (int, double, string, etc.)
 * - Row 3+: Actual data
 * 
 * Supports:
 * - Type-aware parsing based on schema
 * - Column name access
 * - Automatic type conversion
 * - Whitespace trimming
 */
class CSVReader {
private:
    std::vector<std::string> columnNames;
    std::vector<std::string> columnTypes;
    std::vector<std::vector<std::string>> data;
    char delimiter;
    
public:
    /**
     * @brief Constructor that reads and parses CSV file
     * 
     * @param filename Path to the CSV file
     * @param delimiter Character used to separate values (default: ',')
     * @throws std::runtime_error if file cannot be opened or format is invalid
     */
    CSVReader(const std::string& filename, char delimiter = ',') 
        : delimiter(delimiter) {
        readFile(filename);
    }
    
    /**
     * @brief Get column names from first row
     * 
     * @return Vector of column names
     */
    const std::vector<std::string>& getColumnNames() const {
        return columnNames;
    }
    
    /**
     * @brief Get column types from second row
     * 
     * @return Vector of column types (int, double, string, etc.)
     */
    const std::vector<std::string>& getColumnTypes() const {
        return columnTypes;
    }
    
    /**
     * @brief Get all data rows as strings
     * 
     * @return 2D vector where each row is a vector of string values
     */
    const std::vector<std::vector<std::string>>& getData() const {
        return data;
    }
    
    /**
     * @brief Get data converted to double values
     * 
     * Converts all data to double type based on column types.
     * Skips columns that are not numeric.
     * 
     * @return 2D vector of doubles (only numeric columns)
     * @throws std::runtime_error if conversion fails
     */
    std::vector<std::vector<double>> getDataAsDouble() const {
        std::vector<std::vector<double>> doubleData;
        
        for (const auto& row : data) {
            std::vector<double> doubleRow;
            for (size_t i = 0; i < row.size(); ++i) {
                const std::string& type = columnTypes[i];
                if (type == "double" || type == "int" || type == "float" || type == "Continuous") {
                    try {
                        doubleRow.push_back(std::stod(row[i]));
                    } catch (const std::exception& e) {
                        throw std::runtime_error(
                            "Cannot convert '" + row[i] + "' to double in column '" 
                            + columnNames[i] + "'");
                    }
                }
            }
            doubleData.push_back(doubleRow);
        }
        
        return doubleData;
    }
    
    /**
     * @brief Get data converted to int values
     * 
     * Converts all data to int type based on column types.
     * Skips columns that are not integer type.
     * 
     * @return 2D vector of integers (only int columns)
     * @throws std::runtime_error if conversion fails
     */
    std::vector<std::vector<int>> getDataAsInt() const {
        std::vector<std::vector<int>> intData;
        
        for (const auto& row : data) {
            std::vector<int> intRow;
            for (size_t i = 0; i < row.size(); ++i) {
                const std::string& type = columnTypes[i];
                if (type == "int" || type == "Integer") {
                    try {
                        intRow.push_back(std::stoi(row[i]));
                    } catch (const std::exception& e) {
                        throw std::runtime_error(
                            "Cannot convert '" + row[i] + "' to int in column '" 
                            + columnNames[i] + "'");
                    }
                }
            }
            intData.push_back(intRow);
        }
        
        return intData;
    }
    
    /**
     * @brief Get specific column by name as doubles
     * 
     * @param columnName Name of the column
     * @return Vector of double values for that column
     * @throws std::runtime_error if column not found or conversion fails
     */
    std::vector<double> getColumnAsDouble(const std::string& columnName) const {
        int colIndex = getColumnIndex(columnName);
        std::vector<double> columnData;
        
        for (const auto& row : data) {
            try {
                columnData.push_back(std::stod(row[colIndex]));
            } catch (const std::exception& e) {
                throw std::runtime_error(
                    "Cannot convert '" + row[colIndex] + "' to double in column '" 
                    + columnName + "'");
            }
        }
        
        return columnData;
    }
    
    /**
     * @brief Get specific column by name as strings
     * 
     * @param columnName Name of the column
     * @return Vector of string values for that column
     * @throws std::runtime_error if column not found
     */
    std::vector<std::string> getColumnAsString(const std::string& columnName) const {
        int colIndex = getColumnIndex(columnName);
        std::vector<std::string> columnData;
        
        for (const auto& row : data) {
            columnData.push_back(row[colIndex]);
        }
        
        return columnData;
    }
    
    /**
     * @brief Get number of rows (excluding header and type row)
     * 
     * @return Number of data rows
     */
    size_t getRowCount() const {
        return data.size();
    }
    
    /**
     * @brief Get number of columns
     * 
     * @return Number of columns
     */
    size_t getColumnCount() const {
        return columnNames.size();
    }
    
    /**
     * @brief Print CSV structure (headers and types)
     */
    void printSchema() const {
        std::cout << "Column Names: ";
        for (const auto& name : columnNames) {
            std::cout << name << " | ";
        }
        std::cout << std::endl;
        
        std::cout << "Column Types: ";
        for (const auto& type : columnTypes) {
            std::cout << type << " | ";
        }
        std::cout << std::endl;
        std::cout << "Data Rows: " << getRowCount() << std::endl;
    }

private:
    /**
     * @brief Read and parse the CSV file
     * 
     * @param filename Path to the CSV file
     */
    void readFile(const std::string& filename) {
        std::ifstream file(filename);
        if (!file.is_open()) {
            throw std::runtime_error("Cannot open file: " + filename);
        }
        
        std::string line;
        int lineNum = 0;
        
        while (std::getline(file, line)) {
            if (line.empty()) continue;
            
            if (lineNum == 0) {
                // Parse column names
                columnNames = parseLine(line);
            } else if (lineNum == 1) {
                // Parse column types
                columnTypes = parseLine(line);
                if (columnTypes.size() != columnNames.size()) {
                    throw std::runtime_error(
                        "Number of types doesn't match number of column names");
                }
            } else {
                // Parse data rows
                std::vector<std::string> row = parseLine(line);
                if (row.size() != columnNames.size()) {
                    throw std::runtime_error(
                        "Row " + std::to_string(lineNum) + " has inconsistent column count");
                }
                data.push_back(row);
            }
            
            lineNum++;
        }
        
        file.close();
        
        if (columnNames.empty() || columnTypes.empty()) {
            throw std::runtime_error("CSV file must have at least header and type rows");
        }
    }
    
    /**
     * @brief Parse a single CSV line into tokens
     * 
     * @param line The line to parse
     * @return Vector of parsed values (strings)
     */
    std::vector<std::string> parseLine(const std::string& line) {
        std::vector<std::string> tokens;
        std::stringstream ss(line);
        std::string token;
        
        while (std::getline(ss, token, delimiter)) {
            token = trim(token);
            tokens.push_back(token);
        }
        
        return tokens;
    }
    
    /**
     * @brief Trim leading and trailing whitespace from a string
     * 
     * @param str The string to trim
     * @return Trimmed string
     */
    static std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (std::string::npos == first) {
            return "";
        }
        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, (last - first + 1));
    }
    
    /**
     * @brief Find column index by name
     * 
     * @param columnName Name of the column
     * @return Column index
     * @throws std::runtime_error if column not found
     */
    int getColumnIndex(const std::string& columnName) const {
        for (size_t i = 0; i < columnNames.size(); ++i) {
            if (columnNames[i] == columnName) {
                return i;
            }
        }
        throw std::runtime_error("Column not found: " + columnName);
    }
};
