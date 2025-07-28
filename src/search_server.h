#pragma once

#include <string>
#include <vector>
#include <utility>
#include "inverted_index.h"  // Включаем заголовочный файл с InvertedIndex

// Структура для представления итогового результата поиска
struct RelativeIndex {
    size_t doc_id;  // Уникальный идентификатор документа
    float rank;     // Рейтинг релевантности документа

    bool operator==(const RelativeIndex& other) const {
        return doc_id == other.doc_id && rank == other.rank;
    }
};

// Класс поискового сервера
class SearchServer {
public:
    explicit SearchServer(InvertedIndex& index);  // Конструктор принимает ссылку на инвертированный индекс

    // Метод выполняет поиск по списку запросов
    std::vector<std::vector<RelativeIndex>> Search(const std::vector<std::string>& queries);

private:
    InvertedIndex& index_;  // Ссылка на объект инвертированного индекса
};
