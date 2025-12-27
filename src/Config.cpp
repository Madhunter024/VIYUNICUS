#include "Config.h"
#include <fstream>
#include <iostream>
#include <sstream>

Config::Config(const std::string& filename) {
    size_t last_slash = filename.find_last_of("/");
    if (last_slash != std::string::npos) {
        config_dir = filename.substr(0, last_slash + 1);
    }

    std::ifstream configFile(filename);
    if (!configFile.is_open()) {
        std::cerr << "Warning: Could not open config file " << filename << ". Using default values." << std::endl;
        return;
    }

    std::string line;
    while (std::getline(configFile, line)) {
        std::istringstream is_line(line);
        std::string key;
        if (std::getline(is_line, key, '=')) {
            std::string value;
            if (std::getline(is_line, value)) {
                // Trim whitespace from key and value
                key.erase(0, key.find_first_not_of(" \t"));
                key.erase(key.find_last_not_of(" \t") + 1);
                value.erase(0, value.find_first_not_of(" \t"));
                value.erase(value.find_last_not_of(" \t") + 1);
                data[key] = value;
            }
        }
    }
}

Config::~Config() {
}

const std::string& Config::getConfigDir() const {
    return config_dir;
}

int Config::getInt(const std::string& key, int defaultValue) const {
    auto it = data.find(key);
    if (it != data.end()) {
        try {
            return std::stoi(it->second);
        } catch (const std::exception& e) {
            std::cerr << "Error parsing int value for key '" << key << "'. Using default value." << std::endl;
        }
    }
    return defaultValue;
}

double Config::getDouble(const std::string& key, double defaultValue) const {
    auto it = data.find(key);
    if (it != data.end()) {
        try {
            return std::stod(it->second);
        } catch (const std::exception& e) {
            std::cerr << "Error parsing double value for key '" << key << "'. Using default value." << std::endl;
        }
    }
    return defaultValue;
}

std::string Config::getString(const std::string& key, const std::string& defaultValue) const {
    auto it = data.find(key);
    if (it != data.end()) {
        return it->second;
    }
    return defaultValue;
}
