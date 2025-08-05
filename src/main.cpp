#include <iostream>
#include "converter_json.h"
#include "inverted_index.h"
#include "search_server.h"

// Вспомогательная функция для преобразования типа данных
std::vector<std::vector<std::pair<int, float>>> ConvertToPairFormat(const std::vector<std::vector<RelativeIndex>>& results) {
    std::vector<std::vector<std::pair<int, float>>> converted_results;
    for (const auto& row : results) {
        std::vector<std::pair<int, float>> pairs_row;
        for (const auto& item : row) {
            pairs_row.emplace_back(item.doc_id, item.rank);
        }
        converted_results.push_back(pairs_row);
    }
    return converted_results;
}

int main(int argc, char* argv[]) {
    try {
        ConverterJSON converter;
        std::vector<std::string> docs = converter.GetTextDocuments();
        std::vector<std::string> queries = converter.GetRequests();
        int responses_limit = converter.GetResponsesLimit();

        // Проверка наличия документов и запросов
        if (docs.empty()) {
            throw std::runtime_error("No documents found in config.json");
        }
        if (queries.empty()) {
            throw std::runtime_error("No queries found in requests.json");
        }

        InvertedIndex index;
        index.UpdateDocumentBase(docs);

        SearchServer server(index);
        auto raw_results = server.Search(queries); // raw_results типа std::vector<std::vector<RelativeIndex>>

        // Преобразование результата поиска
        auto results = ConvertToPairFormat(raw_results);
        converter.PutAnswers(results);
    } catch (const std::exception &ex) {
        std::cerr << "Error: " << ex.what() << std::endl;
        return EXIT_FAILURE;
    }
    return EXIT_SUCCESS;
}
