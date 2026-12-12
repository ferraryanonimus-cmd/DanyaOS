//
// Created by ferra on 07.07.2026.
//


#include "Parser.hpp"
#include "Dispatcher.hpp"
#include "CMD_manager.hpp"
#include "Types.hpp"

#include <string>
#include <iostream>
#include <sstream>
#include <vector>

void run_parser() {
    system("chcp 65001");
    print("Welcome to DanyaOS 2.02!");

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
        
        CommandData cmd;
        
        input = request_input("enter command: ");

        std::vector<std::string*> args_and_cmd{&cmd.command, &cmd.argument, &cmd.argument2};

        std::stringstream ss(input);

        for (std::string* a : args_and_cmd) {
            if (!(ss >> *a)) {
                break;
            }
        }

        if (Execute_command(cmd)) {
            break;
        }
    }
}

