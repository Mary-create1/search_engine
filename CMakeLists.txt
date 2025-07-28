cmake_minimum_required(VERSION 3.14)
project(SearchEngine VERSION 1.0 LANGUAGES CXX)

# Стандарт C++ и проверка стандартов
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# === AUTO-FETCHING LIBRARIES ===
include(FetchContent)

# Скачиваем и интегрируем Google Test
FetchContent_Declare(
        googletest
        URL https://github.com/google/googletest/archive/release-1.11.0.tar.gz
)
FetchContent_MakeAvailable(googletest)

# Скачиваем и интегрируем nlohmann/json
FetchContent_Declare(
        nlohmann_json
        URL https://github.com/nlohmann/json/archive/v3.11.2.zip
)
FetchContent_MakeAvailable(nlohmann_json)

# Добавляем путь к заголовочным файлам nlohmann/json
include_directories(${nlohmann_json_SOURCE_DIR}/single_include)

# Добавляем собственные заголовочные файлы
include_directories(${PROJECT_SOURCE_DIR}/src)

# === MAIN PROJECT TARGET ===
add_executable(SearchEngine
        src/main.cpp
        src/converter_json.cpp
        src/inverted_index.cpp
        src/search_server.cpp
        )

# === TEST BUILD ===
add_executable(SearchEngineTests
        src/tests/test_converter_json.cpp
        src/tests/test_inverted_index.cpp
        src/tests/test_search_server.cpp
        src/converter_json.cpp  # <--- Добавляем сюда реализацию ConverterJSON
        src/inverted_index.cpp  # <--- Добавляем сюда реализацию InvertedIndex
        src/search_server.cpp   # <--- Добавляем сюда реализацию SearchServer
        )

# Подключаем библиотеку Google Test к тестам
target_link_libraries(SearchEngineTests PRIVATE gtest gtest_main)

# Включаем модульное тестирование
enable_testing()

# Регистрация тестов
add_test(NAME SearchEngineTests COMMAND SearchEngineTests)

# Пакет инсталляции (при необходимости)
install(TARGETS SearchEngine DESTINATION bin)
