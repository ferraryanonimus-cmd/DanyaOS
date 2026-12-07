//
// Created by ferra on 03.07.2026.
//

#pragma once

#include <string>
#include <map>
#include <unordered_map>

void init_commands();
void init_objects();

struct Registry {
    int id; std::string description;

    Registry() : id(0) {} // Конструктор по умолчанию.
    Registry(const int Id, std::string Description) : id(Id), description(std::move(Description)) {}
}; // Ссылка весит 8 байт, поэтому конструктор берёт Id без ссылки. (int весит 4 байт).

inline std::map<std::string, Registry> commands; 
inline std::unordered_map<std::string, short> objects;