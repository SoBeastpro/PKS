cmake_minimum_required(VERSION 3.10)
project(KeyValueServer LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_executable(kv_server main.cpp)

target_include_directories(kv_server PUBLIC include)

target_sources(kv_server PRIVATE
    src/KeyValueStore.cpp
    src/LockManager.cpp
    src/TransactionContext.cpp
    src/ClientHandler.cpp
    src/Server.cpp
)

if(WIN32)
    target_link_libraries(kv_server PRIVATE ws2_32)
else()
    target_link_libraries(kv_server PRIVATE pthread)
endif()

if(CMAKE_CXX_COMPILER_ID MATCHES "GNU|Clang")
    target_compile_options(kv_server PRIVATE -Wall -Wextra)
endif()