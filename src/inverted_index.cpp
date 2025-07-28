#include "inverted_index.h"
#include <sstream>
#include <algorithm>

// Метод обновляет индекс на основе нового набора документов
void InvertedIndex::UpdateDocumentBase(const std::vector<std::string>& documents) {
    docs_.clear();
    freq_dict_.clear();

    for (size_t doc_id = 0; doc_id < documents.size(); ++doc_id) {
        std::istringstream stream(documents[doc_id]); // Поток для разбора текста
        std::string word;
        while (stream >> word) {
            if (freq_dict_.find(word) == freq_dict_.end()) {
                freq_dict_[word] = {}; // Создаем новый элемент в словаре
            }
            bool exists = false;
            for (auto& entry : freq_dict_[word]) {
                if (entry.doc_id == doc_id) {
                    entry.count++; // Увеличим счетчик, если слово уже встречено ранее
                    exists = true;
                    break;
                }
            }
            if (!exists) {
                freq_dict_[word].push_back({doc_id, 1}); // Новое появление слова
            }
        }
        docs_.push_back(documents[doc_id]); // Сохраняем оригинальный текст документа
    }
}

// Метод возвращает список записей для заданного слова
std::vector<Entry> InvertedIndex::GetWordCount(const std::string& word) {
    if (freq_dict_.find(word) != freq_dict_.end()) {
        return freq_dict_[word]; // Вернем записи для слова
    }
    return {}; // Если слово не найдено, возвращаем пустой вектор
}
