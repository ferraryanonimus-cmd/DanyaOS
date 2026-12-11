//
// Created by ferra on 12.07.2026.
//

#pragma once

#include <string>

struct Read_Result {
    short status;
    std::string content;
};

bool clear();
short create_file(const std::string& file_name);
short create_dir(const std::string& dir_name);
short remove_file(const std::string& file_name);
Read_Result read_file(const std::string& file_name);
short rewrite_file(const std::string& file_name, const std::string& content);
short append_file(const std::string& file_name, const std::string& content);
short move_object(const std::string& object_name, const std::string& path);
Read_Result files_list();
short create_window(const std::string& window_name);
void help_function();
short run_file(const std::string& file_name);