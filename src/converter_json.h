// converter_json.h
#pragma once

#include <string>
#include <vector>
#include <stdexcept>  // Для выбрасывания исключений
#include <nlohmann/json.hpp>

using json = nlohmann::json;

class ConverterJSON {
public:
    ConverterJSON() = default;

    /**
     * Получает список документов из config.json
     */
    std::vector<std::string> GetTextDocuments();

    /**
     * Читает ограничение на количество ответов из config.json
     */
    int GetResponsesLimit();

    /**
     * Получает запросы из requests.json
     */
    std::vector<std::string> GetRequests();

    /**
     * Записывает результаты поиска в answers.json
     */
    void PutAnswers(const std::vector<std::vector<std::pair<int, float>>>& answers);

private:
    /**
     * Загрузка JSON-контента из указанного файла
     *
     * @param filename Имя файла
     * @throws runtime_error Если файл не найден или невозможно разобрать JSON
     */
    json LoadJsonFromFile(const std::string& filename);

    // Друзья позволяют тестам вызвать закрытые методы для более глубокого покрытия тестами
    friend class TestCaseConverterJSON_TestLoadConfig_Test;
    friend class TestCaseConverterJSON_TestGetFiles_Test;
    friend class TestCaseConverterJSON_TestGetRequests_Test;
};
