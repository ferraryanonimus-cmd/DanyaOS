cmake_minimum_required(VERSION 3.20)
project(untitled C CXX)


# Включаем современный стандарт C++ для поддержки std::move и прочих фишек
set(CMAKE_CXX_STANDARD 20)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# --- Lua ---
file(GLOB LUA_SOURCES "external/lua/*.c")
# Исключаем файлы со своим main(), чтобы не конфликтовали с нашим main.cpp
list(REMOVE_ITEM LUA_SOURCES
        "${CMAKE_SOURCE_DIR}/external/lua/lua.c"
        "${CMAKE_SOURCE_DIR}/external/lua/luac.c"
        "${CMAKE_SOURCE_DIR}/external/lua/onelua.c"
)
add_library(lua_lib STATIC ${LUA_SOURCES})
target_include_directories(lua_lib PUBLIC external/lua)

# Главная строчка: перечисляем ВСЕ файлы реализации (.cpp)
add_executable(untitled main.cpp Registry.cpp Parser.cpp Dispatcher.cpp Kernel.hpp Kernel.cpp
        CMD_manager.cpp
        CMD_manager.hpp
)

target_link_libraries(untitled PRIVATE lua_lib)

if(WIN32)
    set(CMAKE_EXE_LINKER_FLAGS "${CMAKE_EXE_LINKER_FLAGS} -static -static-libgcc -static-libstdc++ -lwinpthread")
endif()
