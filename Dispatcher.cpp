//
// Created by ferra on 09.07.2026.
//

#include "Dispatcher.hpp"
#include "CMD_manager.hpp"

#include <filesystem>

#include "Types.hpp"
#include "Registry.hpp"
#include "Kernel.hpp"
#include <iostream>
#include <thread>


void print_error(int command_id, int object_id, int error_code) {
    switch (command_id) {
        case 3: // create, создать
            if (object_id == 1) { // Файл
                if (error_code == 1) std::cout << "this file already exists." << std::endl;
                if (error_code == 2) std::cout << "Failed to create file." << std::endl;
            } else if (object_id == 2) { // Директория
                if (error_code == 1) std::cout << "Error: Directory already exists." << std::endl;
                if (error_code == 2) std::cout << "Error: Failed to create directory." << std::endl;
                if (error_code == 3) std::cout << "Error: Verification failed." << std::endl;
                if (error_code == 4) std::cout << "Error: Invalid characters in name." << std::endl;
            }
            break;
            
        case 4: // remove, удалить
            if (error_code == 1) std::cout << "Object does not exist." << std::endl;
            if (error_code == 2) std::cout << "Error: Access denied (traversal)." << std::endl;
            if (error_code == 3) std::cout << "Failed to remove object." << std::endl;
            break;
            
        case 5: // read, читать
            if (error_code == 1) std::cout << "Error: File not found." << std::endl;
            if (error_code == 2) std::cout << "Error: Access denied." << std::endl;
            if (error_code == 3) std::cout << "Error: Failed to open file." << std::endl;
            break;
            
        case 6: // overwrite, переписать
            if (error_code == 1) std::cout << "Security error: '../' is forbidden." << std::endl;
            if (error_code == 2) std::cout << "Error: File does not exist." << std::endl;
            if (error_code == 3) std::cout << "Error: Failed to open the file." << std::endl;
            if (error_code == 4) std::cout << "I/O error: Failed to write data." << std::endl;
            break;
            
        case 7: // append, добавить
            if (error_code == 1) std::cout << "ERROR: Access denied." << std::endl;
            if (error_code == 2) std::cout << "ERROR: File not found." << std::endl;
            if (error_code == 3) std::cout << "ERROR: Failed to open the file." << std::endl;
            if (error_code == 4) std::cout << "ERROR: Critical write error." << std::endl;
            break;
            
        case 9: // move, перейти
            if (error_code == 1) std::cout << "ERROR: Source object not found." << std::endl;
            if (error_code == 2) std::cout << "ERROR: Access denied (source)." << std::endl;
            if (error_code == 3) std::cout << "ERROR: Destination not found." << std::endl;
            if (error_code == 4) std::cout << "ERROR: Access denied (destination)." << std::endl;
            if (error_code == 5) std::cout << "ERROR: Destination is not a directory." << std::endl;
            if (error_code == 6) std::cout << "ERROR: Failed to move object." << std::endl;
            break;
            
        default:
            std::cout << "Unknown error. Code: " << error_code << std::endl;
            break;
    }
}
bool Execute_command(CommandData& cmd) {
    auto it = commands.find(cmd.command);
    auto it2 = objects.find(cmd.argument);

    if (it == commands.end()) {
        std::cout << "Command not found: " << cmd.command << std::endl;
        return false;
    } 
    else {
        if (it->second.id != 9 && it->second.id != 8 && it->second.id != 1 && it->second.id != 2 && it->second.id != 10) {
            if (it2 == objects.end()) {
                std::cout << "Unknown object: " << cmd.argument << std::endl;
                return false;
            }
        }
        
        switch (it->second.id) {
            case 1:
                std::cout << "logging out..." << std::endl;
                return true;
                
            case 2:
                if (!clear()) std::cout << "Failed to execute command: " << cmd.command << std::endl;
                return false;
                
            case 3: // create
                switch (it2->second) {
                case 1: {
                    short result = create_file(cmd.argument2);
                    // Если result не 0 — значит ошибка. Отдаем в print_error.
                    if (result != 0) print_error(it->second.id, it2->second, result);
                    return false;
                }
                case 2: {
                    short result = create_dir(cmd.argument2);
                    if (result != 0) print_error(it->second.id, it2->second, result);
                    return false;
                } 
                case 3: {
                    std::thread(create_window, cmd.argument2).detach();
                    return false;
                }
                default:
                    return false;
                }
                
            case 4: // remove
                switch (it2->second) {
                case 1: {
                    short result = remove_file(cmd.argument2);
                    if (result != 0) print_error(it->second.id, it2->second, result);
                    return false;
                }
                case 2: {
                    short result = remove_file(cmd.argument2);
                    if (result != 0) print_error(it->second.id, it2->second, result);
                    return false;
                }
                default:
                    return false;
                }
                
            case 5: // read (тут мы уже это сделали)
                switch (it2->second) {
                    case 1: {
                        Read_Result result = read_file(cmd.argument2);
                        if (result.status != 0) {
                            print_error(it->second.id, it2->second, result.status);
                        } else {
                            std::cout << result.content << std::endl;
                        }
                        return false;
                    }
                default:
                    std::cout << "Error: This command only works with files." << std::endl;
                    return false;
                }
                
            case 6: // overwrite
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
                    
                    short result = rewrite_file(cmd.argument2, content);
                    if (result != 0) print_error(it->second.id, it2->second, result);
                    return false;
                }
                default:
                    return false;
                }
                
            case 7: // append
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

                    short result = append_file(cmd.argument2, content);
                    if (result != 0) print_error(it->second.id, it2->second, result);
                    return false;
                }
                default:
                    return false;
                }
                
            case 8: { // list
                Read_Result result = files_list();
                
                if (result.status != 0) {
                    std::cout << "Error: Failed to list directory contents." << std::endl;
                } else {
                    std::cout << result.content << std::endl;
                }
                return false;
            }
            
            case 9: { // move
                short result = move_object(cmd.argument, cmd.argument2);
                if (result != 0) print_error(it->second.id, it2->second, result);
                return false;
            }
            
            case 10: {
                help_function();
                return false;
            }

            default:
                return false;
        }
    }
}

