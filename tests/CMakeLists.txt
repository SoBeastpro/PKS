cmake_minimum_required(VERSION 3.16)
project(KeyValueServerTests LANGUAGES CXX)

include(FetchContent)
FetchContent_Declare(
  Catch2
  GIT_REPOSITORY https://github.com/catchorg/Catch2.git
  GIT_TAG        v3.8.1
)
FetchContent_MakeAvailable(Catch2)

# ==========================================
# 1. Основной исполняемый файл UNIT-ТЕСТОВ (Catch2)
# ==========================================
add_executable(run_unit_tests test_store.cpp)
target_include_directories(run_unit_tests PRIVATE ../include)
target_link_libraries(run_unit_tests PRIVATE kv_core Catch2::Catch2WithMain)

# ==========================================
# 2. МИНИ-ПРОГРАММЫ СЦЕНАРИЕВ (Пункт 4 задания)
# ==========================================
# Мини-программа 1: Сценарий изоляции
add_executable(scenario_isolation scenario_isolation.cpp)
target_include_directories(scenario_isolation PRIVATE ../include)
target_link_libraries(scenario_isolation PRIVATE kv_core)

# Мини-программа 2: Сценарий отката
add_executable(scenario_rollback scenario_rollback.cpp)
target_include_directories(scenario_rollback PRIVATE ../include)
target_link_libraries(scenario_rollback PRIVATE kv_core)

# Поддержка потоков для Linux
if(NOT WIN32)
    target_link_libraries(run_unit_tests PRIVATE pthread)
    target_link_libraries(scenario_isolation PRIVATE pthread)
    target_link_libraries(scenario_rollback PRIVATE pthread)
endif()