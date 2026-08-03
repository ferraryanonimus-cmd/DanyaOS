//
// Created by ferra on 09.07.2026.
//

#include "Registry.hpp"
#include "Parser.hpp"
#include <windows.h>

int main() {
    init_commands();
    init_objects();

    run_parser();
    return 0;
}