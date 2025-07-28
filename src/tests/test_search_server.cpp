#include <gtest/gtest.h>
#include "search_server.h"
#include "inverted_index.h"

// Базовый тест поиска
TEST(TestCaseSearchServer, TestBasicSearch) {
InvertedIndex index;
std::vector<std::string> docs = {"hello world", "world hello again"};
index.UpdateDocumentBase(docs);

SearchServer server(index);
std::vector<std::string> queries = {"hello", "again"};
auto results = server.Search(queries);

ASSERT_EQ(results.size(), 2); // Двумя запросами ожидаем два результата
ASSERT_EQ(results[0][0].doc_id, 0); // Первый результат для "hello" - первый документ
ASSERT_EQ(results[1][0].doc_id, 1); // Единственный результат для "again" - второй документ
}

// Тест на отсутствие совпадений
TEST(TestCaseSearchServer, TestNoResults) {
InvertedIndex index;
std::vector<std::string> docs = {"foo bar baz"};
index.UpdateDocumentBase(docs);

SearchServer server(index);
std::vector<std::string> queries = {"quux"};
auto results = server.Search(queries);

ASSERT_TRUE(results[0].empty()); // Никаких результатов по запросу "quux"
}
