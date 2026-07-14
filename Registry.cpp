//
// Created by ferra on 05.07.2026.
//

#include "Registry.hpp"

void init_commands() {
    commands["выход"] = Registry(1, "выходит из системы");
    commands["exit"] = Registry(1, "logs out of the system");

    commands["очистить"] = Registry(2, "Очищает окно терминала от выведенного текста");
    commands["clear"] = Registry(2, "Clears the terminal window from the output text");

    commands["create"] = Registry(3, "create a new object");
    commands["создать"] = Registry(3, "создаёт новый объект");
}

void init_objects() {
    objects["file"] = 1;
}