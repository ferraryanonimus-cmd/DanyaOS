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

    commands["remove"] = Registry(4, "delete a object");
    commands["delete"] = Registry(4, "delete a object");
    commands["удалить"] = Registry(4, "удаляет объект");

    commands["read"] = Registry(5, "read a file");
    commands["прочитать"] = Registry(5, "возвращает содержимое файла");

    commands["перезаписать"] = Registry(6, "перезаписывает содержимое файла");
    commands["overwrite"] = Registry(6, "overwrite a file");

    commands["append"] = Registry(7, "append text to a file");
    commands["дописать"] = Registry(7, "записывает новую строку в конец файла");

    commands["list"] = Registry(8, "list of files, directories");
    commands["ls"] = Registry(8, "list of files, directories");
    commands["список"] = Registry(8, "Выводит список файлов, папок");

    commands["move"] = Registry(9, "move a file or dir to a directory");
    commands["переместить"] = Registry(9, "Перемещает файл или папку в папку");

    commands["help"] = Registry(10, "You just entered it");
    commands["помощь"] = Registry(10, "Ты только что её ввёл");

    commands["run"] = Registry(11, "run a file");
    commands["запустить"] = Registry(11, "запускает файл");
}

void init_objects() {
    objects["file"] = 1;
    objects["dir"] = 2;
    objects["window"] = 3;
}