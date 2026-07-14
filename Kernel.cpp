//
// Created by ferra on 12.07.2026.
//

#include <cstdlib>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>

bool clear() {
    return system("cls") == 0;
}

short create_file(const std::string& file_name) {
    if (std::filesystem::exists(file_name)) {
        return 1; // 1 this file already exists.
    }
    std::ofstream file(file_name);

    if (!file.is_open()) return 2; // 2 - failed to open the file.
    file.close();
    return 0;
}