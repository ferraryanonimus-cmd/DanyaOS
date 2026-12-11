//
// Created by Danil_Tkachenco on 10.12.2026.
//

#include <string>
#include <iostream>

void print(const std::string& text) {
    std::cout << text << std::endl;
}

std::string request_input(const std::string& text) {
    std::cout << text;

    std::string result;
    std::getline(std::cin, result);
    return result;
    
}
