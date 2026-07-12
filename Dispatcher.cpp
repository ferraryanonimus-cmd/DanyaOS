//
// Created by ferra on 09.07.2026.
//

#include "Dispatcher.hpp"
#include "Registry.hpp"
#include "Kernel.hpp"
#include <iostream>


bool Execute_command(const std::string& command, const std::string& argument) {
    auto it = commands.find(command);

    if (it == commands.end()) {
        std::cout << "Command not found: " << command << std::endl;
        return false;
    } else {

        switch (it->second.id) {
            case 1:
                std::cout << "logging out..." << std::endl;
                return true;
            case 2:
                if (!clear()) std::cout << "Failed to execute command: " << command << std::endl;
                return false;
            default:
                return false;
        }
    }
}