#include <gtest/gtest.h>
#include "inverted_index.h"

// Простой тест на формирование инвертированного индекса
TEST(TestCaseInvertedIndex, TestCreateIndex) {
InvertedIndex index;
std::vector<std::string> docs = {"hello world", "world hello"};
index.UpdateDocumentBase(docs);

auto entries_world = index.GetWordCount("world");
ASSERT_EQ(entries_world.size(), 2); // Два документа содержат слово "world"
}

// Тест для случая отсутствия слова
TEST(TestCaseInvertedIndex, TestNonExistentWord) {
InvertedIndex index;
std::vector<std::string> docs = {"apple banana", "banana orange"};
index.UpdateDocumentBase(docs);

auto entries_grape = index.GetWordCount("grape");
ASSERT_TRUE(entries_grape.empty()); // Нет документов с словом "grape"
}
