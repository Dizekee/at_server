#pragma once
#include <string>

class CommandParser {
public:
    static bool match(const std::string& pattern, const std::string& input);
    
private:
    static bool matchRecursive(const std::string& pattern, size_t pIdx,
    const std::string& input, size_t iIdx);
};