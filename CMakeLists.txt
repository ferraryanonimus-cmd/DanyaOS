cmake_minimum_required(VERSION 3.20)
project(untitled CXX)

# Включаем современный стандарт C++ для поддержки std::move и прочих фишек
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Главная строчка: перечисляем ВСЕ твои файлы реализации (.cpp)
add_executable(untitled main.cpp Registry.cpp Parser.cpp Dispatcher.cpp Kernel.hpp Kernel.cpp
        CMD_manager.cpp
        CMD_manager.hpp
)

if(WIN32)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static -static-libgcc -static-libstdc++ -lwinpthread")
endif()
