#pragma once

#include <string>
#include <vector>
#include <unordered_map>
#include <mutex>

// Структура для представления записи в индексе (doc_id и частота)
struct Entry {
    size_t doc_id;      // Номер документа
    size_t count;       // Количество вхождений слова в данном документе
    bool operator==(const Entry& other) const {
        return doc_id == other.doc_id && count == other.count;
    }
};

// Класс инвертированного индекса
class InvertedIndex {
public:
    InvertedIndex() = default;
    // Метод обновляет или создает индекс на основе новых документов
    void UpdateDocumentBase(const std::vector<std::string>& documents);
    // Метод получает список записей для указанного слова
    std::vector<Entry> GetWordCount(const std::string& word);
private:
    std::vector<std::string> docs_;                   // Тексты документов
    std::unordered_map<std::string, std::vector<Entry>> freq_dict_; // Словарь частот
    std::mutex mtx_;                                  // Мьютекс для синхронизации доступа к данным
};
