//
// Created by ferra on 12.07.2026.
//

#include <cstdlib>
#include <iostream>
#include <fstream>
#include <filesystem>
#include <string>

#include <windows.h>
#include "Registry.hpp"
#include "CMD_manager.hpp"

LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam) {
    if (uMsg == WM_DESTROY) { // Если пользователь нажал на крестик
        PostQuitMessage(0);
        return 0;
    }
    return DefWindowProc(hwnd, uMsg, wParam, lParam); // Стандартное поведение для всего остального
}

struct Read_Result {
    short status;
    std::string content;
};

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

short create_dir(const std::string& dir_name) {
    if (dir_name.find_first_of("\\/:*?\"<>|") != std::string::npos) return 4;

    if (std::filesystem::exists(dir_name)) return 1;
    if (!std::filesystem::create_directory(dir_name)) return 2;
    if (!std::filesystem::exists(dir_name)) return 3;

    return 0;
}

short remove_file(const std::string& file_name) {
    if (file_name.find("../") != std::string::npos) return 2;
    if (!std::filesystem::exists(file_name)) return 1;

    if (std::filesystem::remove_all(file_name)) return 0;
    else return 3;
}

Read_Result read_file(const std::string& file_name) {
    if (!std::filesystem::exists(file_name)) return {1};
    if (file_name.find("../") != std::string::npos) return {2};

    std::ifstream file(file_name);
    if (!file.is_open()) return {3};

    std::string line;
    std::string content;
    while (std::getline(file, line)) {
        content += line + "\n";
    }
    return {0, content};
}

short rewrite_file(const std::string& file_name, const std::string& content) {
    if (file_name.find("../") != std::string::npos) return 1;
    if (!std::filesystem::exists(file_name)) return 2;

    std::ofstream file(file_name);
    if (!file.is_open()) return 3;

    if (file << content) {
        file.close();
        return 0;
    }
    else return 4;
}

short append_file(const std::string& file_name, const std::string& content) {
    if (file_name.find("../") != std::string::npos) return 1;
    if (!std::filesystem::exists(file_name)) return 2;

    std::ofstream file(file_name, std::ios::app);
    if (!file.is_open()) return 3;

    if (file << content << std::endl) {
        file.close();
        return 0;
    } else return 4;
}

Read_Result files_list() {
    try {
        std::string content;
        std::filesystem::path dir = std::filesystem::current_path();

        for (const auto& entry : std::filesystem::directory_iterator(dir)) {
            if (entry.is_directory()) {
                content += "[Directory] " + entry.path().filename().string() + "\n";
            } else {
                content += "[File] " + entry.path().filename().string() + "\n";
            }
        }
        return {0, content};
    } catch (...) {
        return {1};
    }
}

short move_object(const std::string& object_name, const std::string& path) {
    try {
        if (!std::filesystem::exists(object_name)) return 1;
        if (object_name.find("../") != std::string::npos) return 2;
        if (!std::filesystem::exists(path)) return 3;
        if (path.find("../") != std::string::npos) return 4;
        if (!std::filesystem::is_directory(path)) return 5;

        std::filesystem::rename(object_name, std::filesystem::path(path) / std::filesystem::path(object_name).filename());
        return 0;
    }

    catch (...) {
        return 6;
    }
}

void create_window(const std::string& window_name) {
    WNDCLASS wc = {};
    wc.lpfnWndProc = WindowProc;
    wc.lpszClassName = "DAnyaOS_Window";
    RegisterClass(&wc);

    HWND hwnd = CreateWindowEx(
    0, "DAnyaOS_Window", window_name.c_str(),
    WS_OVERLAPPEDWINDOW,
    CW_USEDEFAULT, CW_USEDEFAULT, 500, 350,
    nullptr, nullptr, nullptr, nullptr
    );
    ShowWindow(hwnd, SW_SHOW);
    MSG msg = {};
    while (GetMessage(&msg, nullptr, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }
}

void help_function() {
    for (const auto& [key, value] : commands) {
        std::cout << key << ": " << value.description << "\n";
    }
}

short run_file(const std::string& file_name) {
    try {
        print("DanyaOS can’t run files yet, but everything will be available soon!");
        return 0;
    } catch (...) {
        return 1;
    }
}