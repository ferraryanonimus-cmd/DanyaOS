//
// Created by ferra on 07.07.2026.
//


#include "Parser.hpp"
#include "Dispatcher.hpp"
#include <string>
#include <iostream>
#include <sstream>
#include <vector>

void run_parser() {
    system("chcp 65001");
    std::cout << "Welcome to DanyaOS 2.02! (Beta 1)" << std::endl;

    std::string input;
    std::string command;
    std::string arg;
    std::string arg2;

    while (true) {
        input.clear();
        command.clear();
        arg.clear();
        arg2.clear();

        //bool space_is_found = false;
        //int space_position = 0; на всякий случай оставлю.

        std::cout << "Enter command: ";
        std::getline(std::cin, input);

        std::vector<std::string*> args_and_cmd{&command, &arg, &arg2};

        std::stringstream ss(input);

        for (std::string* a : args_and_cmd) {
            if (!(ss >> *a)) {
                break;
            }
        }

        if (Execute_command(command, arg, arg2)) {
            break;
        }
    }
}

/*
    for (int i = 0; i < input.length(); i++) {
        if (input[i] == ' ') {
            space_is_found = true;
            space_position = i;
        } else {
            command += input[i];
        }
        if (space_is_found) {break;}
    }

if (space_is_found) {
    space_is_found = false;
    for (int i = space_position+1; i < input.length(); i++) {
        if (input[i] == ' ') {
            space_position = i;
            space_is_found = true;
            break;
        }
        arg += input[i];
    }
}

if (space_is_found) {
    for (int i = space_position+1; i < input.length(); i++) {
        arg2 += input[i];
    }
}
*/