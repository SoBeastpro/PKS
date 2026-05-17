cmake_minimum_required(VERSION 3.10)
project(KeyValueServer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Создаем библиотеку из нашего ядра, чтобы её можно было подключить и к серверу, и к тестам
add_library(kv_core STATIC
    src/KeyValueStore.cpp
    src/LockManager.cpp
    src/TransactionContext.cpp
)
target_include_directories(kv_core PUBLIC include)

# Основной сервер
add_executable(kv_server main.cpp src/ClientHandler.cpp src/Server.cpp)
target_link_libraries(kv_server PRIVATE kv_core)

if(WIN32)
    target_link_libraries(kv_server PRIVATE ws2_32)
else()
    target_link_libraries(kv_server PRIVATE pthread)
endif()

# ПОДКЛЮЧАЕМ ДИРЕКТОРИЮ ТЕСТОВ
add_subdirectory(tests)

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(kv_core PRIVATE -Wall -Wextra)
    target_compile_options(kv_server PRIVATE -Wall -Wextra)
endif()