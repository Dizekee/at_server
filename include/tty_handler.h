#pragma once
#include <string>

class TTYHandler {
public:
    bool open(const std::string& device);
    void close();
    bool readCommand(std::string& command);
    bool sendResponse(const std::string& response);
    bool isOpen() const;

private:
    int fd_ = -1;
    std::string buffer_;
    bool configure();
};