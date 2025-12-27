#ifndef CONFIG_H
#define CONFIG_H

#include <string>
#include <map>

class Config {
public:
    Config(const std::string& filename);
    ~Config();

    int getInt(const std::string& key, int defaultValue) const;
    double getDouble(const std::string& key, double defaultValue) const;
    std::string getString(const std::string& key, const std::string& defaultValue) const;
    const std::string& getConfigDir() const;

private:
    std::map<std::string, std::string> data;
    std::string config_dir;
};

#endif // CONFIG_H
