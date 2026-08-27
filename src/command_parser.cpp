#include "../include/command_parser.h"

using namespace std;

bool CommandParser::match(const string& pattern, const string& input) {
    if (pattern.find_first_of(".*[") == string::npos) {
        return pattern == input;
    }

    return matchRecursive(pattern, 0, input, 0);
}

bool CommandParser::matchRecursive(const string& pattern, size_t pIdx, const string& input, size_t iIdx) {
    if (pIdx >= pattern.length()) {
        return iIdx >= input.length();
    }
    
    // обработка *
    if (pattern[pIdx] == '*') {
        if (matchRecursive(pattern, pIdx + 1, input, iIdx)) {
            return true;
        }
        if (iIdx < input.length() && matchRecursive(pattern, pIdx, input, iIdx + 1)) {
            return true;
        }
        return false;
    }

    // обработка . 
    if (pattern[pIdx] == '.') {
        if (iIdx >= input.length()) return false;
        return matchRecursive(pattern, pIdx + 1, input, iIdx + 1);
    }

    // обработка []
    if (pattern[pIdx] == '[') {
        size_t endPoint = pattern.find(']', pIdx);
        if (endPoint == string::npos) {
            return false;
        }

        if (iIdx >= input.length()) return false;

        string charClass = pattern.substr(pIdx + 1, endPoint - pIdx - 1);
        char ch = input[iIdx];
        bool matched = false;

        for (size_t i = 0; i < charClass.length(); ++i) {
            if (i + 2 < charClass.length() && charClass[i + 1] == '-') {
                char start = charClass[i];
                char end = charClass[i + 2];
                if (ch >= start && ch <= end) {
                    matched = true;
                    break;
                }
                i += 2;
            } else {
                if (ch == charClass[i]) {
                    matched = true;
                    break;
                }
            }
        }

        if (matched) {
            return matchRecursive(pattern, endPoint + 1, input, iIdx + 1);
        }
        return false;
    }

    // обработка обычного символа
    if (iIdx >= input.length() || pattern[pIdx] != input[iIdx]) {
        return false;
    }
    return matchRecursive(pattern, pIdx + 1, input, iIdx + 1);
}