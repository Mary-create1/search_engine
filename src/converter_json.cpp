#include "converter_json.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <nlohmann/json.hpp>
#include <filesystem>
#include <algorithm> // Для std::transform

using json = nlohmann::json;
namespace fs = std::filesystem;

// Функция для нормализации слов (приведение к нижнему регистру)
std::string normalize(const std::string& word) {
    std::string normalized_word = word;
    std::transform(normalized_word.begin(), normalized_word.end(), normalized_word.begin(), ::tolower);
    return normalized_word;
}

// Загрузка JSON-данных из файла
json ConverterJSON::LoadJsonFromFile(const std::string& filename) {
    if (!fs::exists(filename)) {
        throw std::runtime_error("File doesn't exist: " + filename);
    }
    std::ifstream ifs(filename);
    if (!ifs.is_open()) {
        throw std::runtime_error("Failed to open file: " + filename);
    }
    json j;
    ifs >> j;
    return j;
}

// Получение текста документов из файлов, указанных в config.json
std::vector<std::string> ConverterJSON::GetTextDocuments() {
    json config = LoadJsonFromFile("config.json");
    std::vector<std::string> docs;

    // Проверяем, что секция "files" существует
    if (!config.contains("files")) {
        throw std::runtime_error("Section 'files' not found in config.json");
    }

    // Сначала собираем список путей к файлам
    std::vector<std::string> file_paths;
    for (auto& path : config["files"]) {
        file_paths.push_back(path.get<std::string>());
    }

    // Открываем каждый файл и добавляем его содержимое в список документов
    for (const auto& path : file_paths) {
        std::ifstream file(path);
        if (!file.is_open()) {
            throw std::runtime_error("Could not open file: " + path);
        }
        std::stringstream buffer;
        buffer << file.rdbuf();
        docs.push_back(buffer.str());
    }

    return docs;
}

// Получение лимита максимальных ответов из config.json
int ConverterJSON::GetResponsesLimit() {
    json config = LoadJsonFromFile("config.json");
    if (!config.contains("config")) {
        return 5; // Значение по умолчанию
    }
    auto responses_value = config["config"]["max_responses"];
    if (responses_value.is_number_integer()) {
        return responses_value.get<int>();
    } else {
        return 5;
    }
}

// Получение списка запросов из requests.json
std::vector<std::string> ConverterJSON::GetRequests() {
    json reqs = LoadJsonFromFile("requests.json");
    return reqs["requests"].get<std::vector<std::string>>();
}

// Сохранение результатов поиска в файл answers.json
void ConverterJSON::PutAnswers(const std::vector<std::vector<std::pair<int, float>>>& answers) {
    json answer_json;
    answer_json["answers"] = {};
    for (size_t i = 0; i < answers.size(); ++i) {
        json current_answer;
        current_answer["result"] = !answers[i].empty();
        if (!current_answer["result"].get<bool>()) {
            continue;
        }
        current_answer["relevance"] = {};
        for (auto& pair : answers[i]) {
            current_answer["relevance"][std::to_string(pair.first)] = pair.second;
        }
        answer_json["answers"]["request" + std::to_string(i+1)] = current_answer;
    }

    std::ofstream out("answers.json");
    out << answer_json.dump(4);
}
