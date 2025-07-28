#include <gtest/gtest.h>
#include "converter_json.h"

// Тестируем возможность загрузки конфига
TEST(TestCaseConverterJSON, TestLoadConfig) {
ConverterJSON conv;
auto config = conv.LoadJsonFromFile("config.json");
ASSERT_TRUE(config.contains("config")); // Должно присутствовать поле "config"
}

// Тестируем получение путей к файлам
TEST(TestCaseConverterJSON, TestGetFiles) {
ConverterJSON conv;
auto paths = conv.GetTextDocuments();
ASSERT_GE(paths.size(), 1); // Минимум один файл должен быть указан
}

// Тестируем получение запросов
TEST(TestCaseConverterJSON, TestGetRequests) {
ConverterJSON conv;
auto requests = conv.GetRequests();
ASSERT_GE(requests.size(), 1); // Должен быть минимум один запрос
}
