#include "../include/dictionary_loader.h"
#include <fstream>
#include <iostream>
#include <algorithm>
#include <vector>
#include <string>
#include <cctype>

using namespace std;

string DictionaryLoader::trim(const string& str) {
    auto start = str.find_first_not_of(" \t\r\n");
    if (start == string::npos) {
        return "";
    }

    auto end = str.find_last_not_of(" \t\r\n");
    return str.substr(start, end - start + 1);
}


bool DictionaryLoader::load(const string& filename) {
    ifstream file(filename);
    if (!file.is_open()) {
        cerr << "error when opening a file" << endl;
        return false;
    }

    clear();

    string line;
    int lineNumber = 0;

    while (getline(file, line)) {
        lineNumber++;

        string trimmedLine = trim(line);

        if (trimmedLine.empty()) {
            continue;
        }

        if (trimmedLine[0] == '#') {
            continue;
        }

        size_t equalsPoint = trimmedLine.find('=');
        if (equalsPoint == string::npos) {
            continue;
        }

        string pattern = trim(trimmedLine.substr(0, equalsPoint));
        string response = trim(trimmedLine.substr(equalsPoint + 1));

        if (pattern.empty() || response.empty()) {
            cerr << "warning line: " << pattern << " " << response << endl;
            continue;
        }

        entries_.push_back({pattern, response});
    }

    file.close();
    return true;
}

const vector<pair<string, string>>& DictionaryLoader::getEntries() const {
    return entries_;
}

void DictionaryLoader::clear() {
    entries_.clear();
}