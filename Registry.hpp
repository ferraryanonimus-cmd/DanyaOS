//
// Created by ferra on 03.07.2026.
//

#pragma once

#include "Types.hpp"
#include <string>
#include <map>
#include <unordered_map>

void init_commands();
void init_objects();

inline std::map<std::string, Registry> commands;
inline std::unordered_map<std::string, short> objects;