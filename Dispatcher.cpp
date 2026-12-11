//
// Created by ferra on 09.07.2026.
//

#include "Dispatcher.hpp"
#include "CMD_manager.hpp"

#include <filesystem>

#include "Registry.hpp"
#include "Kernel.hpp"
#include <iostream>
#include <thread>

bool Execute_command(const std::string& command, const std::string& argument, const std::string& argument2) {
    auto it = commands.find(command);
    auto it2 = objects.find(argument);

    if (it == commands.end()) {
        std::cout << "Command not found: " << command << std::endl;
        return false;
    } else {
        if (it->second.id != 9 && it->second.id != 8 && it->second.id != 1 && it->second.id != 2 && it->second.id != 10) {
            if (it2 == objects.end()) {
                std::cout << "Unknown object: " << argument << std::endl;
                return false;
            }
        }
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
                case 2: {
                    short result = create_dir(argument2);
                    if (result == 1) std::cout << "Error: Directory already exists." << std::endl;
                    if (result == 2) std::cout << "Error: Failed to create directory." << std::endl;
                    if (result == 3) std::cout << "Error: Verification failed (directory was not created)." << std::endl;
                    if (result == 4) std::cout << "Error: Invalid characters in directory name." << std::endl;
                    return false;
                } case 3: {
                    std::thread(create_window, argument2).detach();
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
                case 2: {
                    short result = remove_file(argument2);
                    if (result == 1) std::cout << "dir does not exist." << std::endl;
                    if (result == 2) std::cout << "Error: Access denied. Directory traversal is not allowed." << std::endl;
                    if (result == 3) std::cout << "Failed to remove dir: " << argument2 << std::endl;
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
            case 6:
                switch (it2->second) {
                case 1: {
                    std::string content;
                    std::string line;

                    std::cout << "Enter the text (finish with 'end'): " << std::endl;
                    for (;;) {
                        std::getline(std::cin, line);
                        if (line == "end" || line == "конец") break;
                        content += line + "\n";
                    }
                    short result = rewrite_file(argument2, content);
                    if (result == 1) {
                        std::cout << "Security error: Usage of '../' in path is forbidden.\n";
                    } else if (result == 2) {
                        std::cout << "Error: The specified file does not exist.\n";
                    } else if (result == 3) {
                        std::cout << "Error: Failed to open the file (insufficient permissions or file in use).\n";
                    } else if (result == 4) {
                        std::cout << "I/O error: Failed to write data to the stream.\n";
                    }
                    return false;
                }
                default:
                        return false;
                }
            case 7:
                switch (it2->second) {
                case 1: {
                    std::string content;
                    std::string line;

                    std::cout << "Enter the text (finish with 'end'): " << std::endl;
                    for (;;) {
                        line = request_input();
                        if (line == "end" || line == "конец") break;
                        content += line + "\n";
                    }

                    short result = append_file(argument2, content);
                    if (result == 1) {
                        std::cout << "ERROR: Access denied. Using '../' is not allowed." << std::endl;
                    }
                    else if (result == 2) {
                        std::cout << "ERROR: File not found. The append command requires an existing file." << std::endl;
                    }
                    else if (result == 3) {
                        std::cout << "ERROR: Failed to open the file. It might be in use or lack permissions." << std::endl;
                    }
                    else if (result == 4) {
                        std::cout << "ERROR: Critical error while writing data to the disk." << std::endl;
                    }

                    return false;
                }
                default:
                        return false;
                }
            case 8: {
                Read_Result result = files_list();
                if (result.status == 1) std::cout << "Error: Failed to list directory contents." << std::endl;
                else std::cout << result.content << std::endl;
                return false;
            }
            case 9: {
                short result = move_object(argument, argument2);
                if (result == 1) {
                    std::cout << "ERROR: Source object not found." << std::endl;
                }
                else if (result == 2) {
                    std::cout << "ERROR: Access denied. Using '../' in source path is not allowed." << std::endl;
                }
                else if (result == 3) {
                    std::cout << "ERROR: Destination path not found." << std::endl;
                }
                else if (result == 4) {
                    std::cout << "ERROR: Access denied. Using '../' in destination path is not allowed." << std::endl;
                }
                else if (result == 5) {
                    std::cout << "ERROR: Destination must be a valid directory." << std::endl;
                }
                else if (result == 6) {
                    std::cout << "ERROR: Failed to move object. Check permissions or cross-drive limitations." << std::endl;
                }
                return false;
            }
            case 10: {
                help_function();
            }
            case 11: {
                switch (it2->second) {
                    case 1: {
                        short result = run_file(argument2);
                        return false;
                    }
                    default:
                        return false;
                }
            }
            default:
                return false;
        }
    }
}

