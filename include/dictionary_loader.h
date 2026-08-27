#pragma once
#include <string>
#include <vector>
#include <utility>

class DictionaryLoader {
public:
    bool load(const std::string& filename);
    const std::vector<std::pair<std::string, std::string>>& getEntries() const;
    void clear();

private:
    std::vector<std::pair<std::string, std::string>> entries_;
    static std::string trim(const std::string& str);
};