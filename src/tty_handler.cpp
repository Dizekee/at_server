#include "../include/tty_handler.h"
#include <iostream>
#include <fcntl.h>
#include <unistd.h>
#include <termios.h>
#include <cstring>
#include <cerrno>

using namespace std;

bool TTYHandler::open(const string& device) {
    fd_ = ::open(device.c_str(), O_RDWR | O_NOCTTY);
    if (fd_ == -1) {
        cerr << "Failed to open " << device << ": " << strerror(errno) << endl;
        return false;
    }

    if (!configure()) {
        ::close(fd_);
        fd_ = -1;
        return false;
    }

    cout << "TTY device " << device << " opened successfully" << endl;
    return true;
}

void TTYHandler::close() {
    if (fd_ != -1) {
        ::close(fd_);
        fd_ = -1;
        cout << "TTY device closed" << endl;
    }
}

bool TTYHandler::configure() {
    struct termios tty;
    
    if (tcgetattr(fd_, &tty) != 0) {
        cerr << "Failed to get TTY attributes: " << strerror(errno) << endl;
        return false;
    }

    cfsetospeed(&tty, B115200);
    cfsetispeed(&tty, B115200);

    tty.c_cflag &= ~PARENB;
    tty.c_cflag &= ~CSTOPB;
    tty.c_cflag &= ~CSIZE;
    tty.c_cflag |= CS8;
    tty.c_cflag &= ~CRTSCTS;
    tty.c_cflag |= CREAD | CLOCAL;

    tty.c_lflag &= ~ICANON;
    tty.c_lflag &= ~ECHO;
    tty.c_lflag &= ~ECHOE;
    tty.c_lflag &= ~ECHONL;
    tty.c_lflag &= ~ISIG;

    tty.c_iflag &= ~(IXON | IXOFF | IXANY);
    tty.c_iflag &= ~(INLCR | ICRNL | IGNCR);

    tty.c_oflag &= ~OPOST;
    tty.c_oflag &= ~ONLCR;

    tty.c_cc[VMIN] = 1;
    tty.c_cc[VTIME] = 1;

    if (tcsetattr(fd_, TCSANOW, &tty) != 0) {
        cerr << "Failed to set TTY attributes: " << strerror(errno) << endl;
        return false;
    }

    return true;
}

bool TTYHandler::readCommand(string& command) {
    if (fd_ == -1) {
        return false;
    }

    char ch;
    ssize_t bytesRead;
    
    bytesRead = ::read(fd_, &ch, 1);
    
    if (bytesRead <= 0) {
        if (bytesRead == -1 && errno != EAGAIN && errno != EWOULDBLOCK) {
            cerr << "Read error: " << strerror(errno) << endl;
            return false;
        }
        return false;
    }

    if (ch == '\r' || ch == '\n') {
        if (!buffer_.empty()) {
            command = buffer_;
            buffer_.clear();
            return true;
        }
        return false;
    }

    if (ch >= 32 && ch <= 126) {
        buffer_.push_back(ch);
    }

    return false;
}

bool TTYHandler::sendResponse(const string& response) {
    if (fd_ == -1) {
        return false;
    }

    string formattedResponse = response;
    if (formattedResponse.find("\r\n") == string::npos) {
        formattedResponse += "\r\n";
    }

    ssize_t bytesWritten = ::write(fd_, formattedResponse.c_str(), formattedResponse.length());
    if (bytesWritten < 0) {
        cerr << "Write error: " << strerror(errno) << endl;
        return false;
    }

    return true;
}

bool TTYHandler::isOpen() const {
    return fd_ != -1;
}