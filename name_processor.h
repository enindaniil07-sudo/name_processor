#ifndef NAME_PROCESSOR_H
#define NAME_PROCESSOR_H

#include <string>
#include <vector>

/**
 * @namespace NameUtils
 * @brief Пространство имён для организации функций работы с ФИО
 */
namespace NameUtils {

    /**
     * @class NameProcessor
     * @brief Класс для обработки ФИО с различными операциями
     *
     * Класс предоставляет статические методы для работы с ФИО:
     * - Разделение на составляющие
     * - Форматирование
     * - Валидация
     * - Сортировка
     * - Работа с файлами
     */
    class NameProcessor {
    public:
        /**
         * @brief Разделяет ФИО на фамилию, имя и отчество используя C-строки
         * @param fullName Полное ФИО в виде C-строки
         * @param surname [out] Буфер для фамилии (должен быть предварительно выделен)
         * @param name [out] Буфер для имени (должен быть предварительно выделен)
         * @param patronymic [out] Буфер для отчества (должен быть предварительно выделен)
         * @return true если успешно разделено на 3 части, false в случае ошибки
         */
        static bool splitFullName(const char* fullName,
            char* surname,
            char* name,
            char* patronymic);

        /**
         * @brief Получает инициалы в формате "Фамилия И.О."
         * @param fullName Полное ФИО в виде std::string
         * @return Строка с инициалами или сообщение об ошибке
         */
        static std::string getInitials(const std::string& fullName);

        /**
         * @brief Проверяет корректность формата ФИО
         * @details Проверяет, что ФИО состоит из трёх слов и каждое начинается не с пробела
         * @param fullName Полное ФИО для проверки
         * @return true если формат корректен, false в противном случае
         */
        static bool isValidFormat(const std::string& fullName);

        /**
         * @brief Преобразует ФИО в формат "Фамилия И.О." используя std::string
         * @param fullName Полное ФИО
         * @return ФИО в кратком формате
         */
        static std::string toShortFormat(const std::string& fullName);

        /**
         * @brief Сортирует список ФИО по фамилиям в алфавитном порядке
         * @param names Вектор ФИО для сортировки (сортируется на месте)
         */
        static void sortBySurname(std::vector<std::string>& names);

        /**
         * @brief Читает ФИО из файла
         * @param filename Имя входного файла
         * @return Вектор строк с ФИО (пустой вектор в случае ошибки)
         */
        static std::vector<std::string> readFromFile(const std::string& filename);

        /**
         * @brief Записывает результаты обработки в файл
         * @details Создаёт файл если он не существует, перезаписывает если существует
         * @param filename Имя выходного файла
         * @param names Вектор ФИО для записи
         */
        static void writeToFile(const std::string& filename,
            const std::vector<std::string>& names);
    };

} // namespace NameUtils

#endif // NAME_PROCESSOR_H