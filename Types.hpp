#pragma once
#include <string>
#include <vector>

// "коробка" для чтения файлов
struct Read_Result {
    short status;
    std::string content;
};

// "коробка" для распарсенной команды
struct CommandData {
    std::string command;
    std::string argument;
    std::string argument2;
};

// "коробка" для списка файлов
struct FileEntry {
    std::string name;
    bool is_directory;
};

struct Registry {
    int id; std::string description;

    Registry() : id(0) {} // Конструктор по умолчанию.
    Registry(const int Id, std::string Description) : id(Id), description(std::move(Description)) {}
}; // Ссылка весит 8 байт, поэтому конструктор берёт Id без ссылки. (int весит 4 байт).