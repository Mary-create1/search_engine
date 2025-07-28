# Минимальная версия CMake
cmake_minimum_required(VERSION 3.17)

# Название проекта
project(SearchEngineTests VERSION 1.0 LANGUAGES CXX)

# Используем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Включаем стандартные директории проекта
include_directories("${CMAKE_CURRENT_SOURCE_DIR}" "${CMAKE_CURRENT_BINARY_DIR}")

# Листинг всех тестовых файлов
set(TEST_SOURCES
        test_converter_json.cpp
        test_inverted_index.cpp
        test_search_server.cpp
        )

# Исполняемый файл для тестов
add_executable(${PROJECT_NAME} ${TEST_SOURCES})

# Подключаем локальную копию GTest
target_link_libraries(${PROJECT_NAME} PRIVATE GTest::GTest GTest::Main)

# Включаем поддержку модульных тестов
enable_testing()

# Регистрация наших тестов
add_test(NAME ${PROJECT_NAME} COMMAND ${PROJECT_NAME})

# Возможность отключить тесты при необходимости
option(BUILD_TESTS "Build unit tests" ON)
if(BUILD_TESTS)
    target_compile_definitions(${PROJECT_NAME} PRIVATE BUILDING_TESTS)
else()
    message(WARNING "Тесты отключены.")
endif()
