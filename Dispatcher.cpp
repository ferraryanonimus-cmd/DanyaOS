//
// Created by ferra on 09.07.2026.
//

#include "Dispatcher.hpp"
#include "Registry.hpp"
#include "Kernel.hpp"
#include <iostream>


bool Execute_command(const std::string& command, const std::string& argument, const std::string& argument2) {
    auto it = commands.find(command);
    auto it2 = objects.find(argument);
    if (it2 == objects.end()) {
        std::cout << "Unknown object: " << argument << std::endl;
    }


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
            case 3:
                switch (it2->second) {
                case 1: {
                    short result = create_file(argument2);
                    if (result == 1) std::cout << "this file already exists." << std::endl;
                    if (result == 2) std::cout << "Failed to create file: " << std::endl;
                    return false;
                }
                default:
                        return false;
                }
            case 4:
                switch (it2->second) {
                case 1: {
                    short result = remove_file(argument2);
                    if (result == 1) std::cout << "File does not exist." << std::endl;
                    if (result == 2) std::cout << "Error: Access denied. Directory traversal is not allowed." << std::endl;
                    if (result == 3) std::cout << "Failed to remove file: " << argument2 << std::endl;
                    return false;
                }
                default:
                        return false;
                }
            case 5:
                switch (it2->second) {
                    case 1: {
                        Read_Result result = read_file(argument2);
                        if (result.status == 1) std::cout << "Error: File not found." << std::endl;
                        if (result.status == 2) std::cout << "Error: Access denied. Directory traversal is not allowed." << std::endl;
                        if (result.status == 3) std::cout << "Error: Failed to open file (it might be locked, corrupted, or it is a directory)." << std::endl;
                        if (result.status == 0) std::cout << result.content << std::endl;
                        return false;
                    }
                default:
                        return false;
                }
            default:
                return false;
        }
    }
}