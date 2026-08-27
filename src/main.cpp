#include <string>
#include <iostream>
#include "../include/command_parser.h"
#include "../include/dictionary_loader.h"
#include "../include/tty_handler.h"

using namespace std;

int main(int argc, char* argv[]) {
    cout << "=== AT Server Starting ===" << endl;
    
    string device = "/dev/ttyS0";
    if (argc > 1) {
        device = argv[1];
    }
    cout << "Using TTY device: " << device << endl;
    
    DictionaryLoader loader;
    if (!loader.load("config/commands.csv")) {
        cerr << "Failed to load dictionary!" << endl;
        return 1;
    }
    cout << "Loaded " << loader.getEntries().size() << " commands" << endl;

    TTYHandler tty;
    if (!tty.open(device)) {
        cerr << "Failed to open TTY!" << endl;
        return 1;
    }
    cout << "TTY opened successfully" << endl;
    
    cout << "Waiting for commands..." << endl;
    string command;
    
    while (tty.isOpen()) {
        if (tty.readCommand(command)) {
            cout << "Received: " << command << endl;
            
            bool found = false;
            for (const auto& entry : loader.getEntries()) {
                if (CommandParser::match(entry.first, command)) {
                    tty.sendResponse(entry.second);
                    found = true;
                    break;
                }
            }
            
            if (!found) {
                tty.sendResponse("ERROR");
            }
        }
    }
    
    tty.close();
    cout << "Server stopped" << endl;
    return 0;
}