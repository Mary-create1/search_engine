#include "search_server.h"
#include "inverted_index.h"
#include <algorithm>
#include <numeric>
#include <sstream>               // Для работы с std::istringstream
#include <unordered_set>         // Для использования unordered_set

// Конструктор класса SearchServer, принимающий ссылку на инвертированный индекс
SearchServer::SearchServer(InvertedIndex& index) : index_(index) {}

// Метод для выполнения поиска по списку запросов
std::vector<std::vector<RelativeIndex>> SearchServer::Search(const std::vector<std::string>& queries) {
    std::vector<std::vector<RelativeIndex>> results;

    for (const auto& query : queries) {
        std::istringstream iss(query);                   // Парсим строку запроса
        std::string token;
        std::vector<std::string> words;
        while (iss >> token) {
            words.push_back(token);                      // Достаем все слова из запроса
        }

        // Упорядочиваем слова по увеличению числа документов, содержащих данное слово
        std::sort(words.begin(), words.end(), [&](const std::string& w1, const std::string& w2) {
            return index_.GetWordCount(w1).size() < index_.GetWordCount(w2).size();
        });

        std::unordered_set<size_t> relevant_docs;        // Набор документов, соответствующих запросу

        // Проходим по каждому слову запроса
        for (const auto& word : words) {
            auto entries = index_.GetWordCount(word);    // Получаем список документов для текущего слова
            std::unordered_set<size_t> current_docs;
            for (const auto& entry : entries) {
                current_docs.insert(entry.doc_id);        // Добавляем документы, содержащие текущее слово
            }

            if (relevant_docs.empty()) {
                relevant_docs = current_docs;            // Первоначальные кандидаты
            } else {
                std::vector<size_t> commonDocs(relevant_docs.begin(), relevant_docs.end());
                std::vector<size_t> newDocs(current_docs.begin(), current_docs.end());

                std::sort(commonDocs.begin(), commonDocs.end());
                std::sort(newDocs.begin(), newDocs.end());

                std::vector<size_t> intersectedDocs;
                std::set_intersection(commonDocs.begin(), commonDocs.end(),
                                      newDocs.begin(), newDocs.end(),
                                      std::back_inserter(intersectedDocs));

                relevant_docs.clear();
                relevant_docs.insert(intersectedDocs.begin(), intersectedDocs.end());  // Пересечение кандидатов
            }
        }

        std::vector<RelativeIndex> ranked_results;
        if (!relevant_docs.empty()) {
            // Рассчитываем рейтинги документов
            for (auto doc_id : relevant_docs) {
                float sum_rank = 0.0f;
                for (const auto& word : words) {
                    auto entries = index_.GetWordCount(word);
                    for (const auto& entry : entries) {
                        if (entry.doc_id == doc_id) {
                            sum_rank += static_cast<float>(entry.count);  // Сумма частот
                        }
                    }
                }
                ranked_results.push_back({doc_id, sum_rank / words.size()});  // Нормируем сумму частот
            }

            // Сортируем результаты по убыванию рейтинга
            std::sort(ranked_results.begin(), ranked_results.end(), [](const RelativeIndex& a, const RelativeIndex& b) {
                return a.rank > b.rank || (a.rank == b.rank && a.doc_id < b.doc_id);
            });
        }

        results.push_back(ranked_results);  // Добавляем результат для текущего запроса
    }

    return results;
}
