#include <iostream>
#include <vector>
#include <string>
#include <locale>
#include "name_processor.h"

using namespace NameUtils;

/**
 * @brief Главная функция программы
 * @return 0 при успешном выполнении, 1 при ошибке
 *
 * Программа выполняет следующие действия:
 * 1. Читает список ФИО из файла input.txt
 * 2. Обрабатывает каждое ФИО (проверка формата, создание инициалов)
 * 3. Записывает результаты в файл output.txt
 * 4. Сортирует ФИО по фамилиям и добавляет в вывод
 */
int main() {
    // Устанавливаем локаль для корректной работы с кириллицей UTF-8
    try {
        std::locale::global(std::locale(""));
        std::cout.imbue(std::locale());
    }
    catch (const std::exception& e) {
        std::cout << "Не удалось установить локаль: " << e.what() << std::endl;
        std::cout << "Продолжаем с локалью по умолчанию..." << std::endl;
    }

    std::cout << "==========================================" << std::endl;
    std::cout << "    Программа обработки ФИО" << std::endl;
    std::cout << "==========================================" << std::endl;

    try {
        // Шаг 1: Читаем данные из файла
        std::cout << "Шаг 1: Чтение данных из input.txt..." << std::endl;
        std::vector<std::string> names = NameProcessor::readFromFile("input.txt");

        // Проверяем что данные были успешно прочитаны
        if (names.empty()) {
            std::cout << "Программа завершена: файл пуст или не содержит корректных данных." << std::endl;
            return 1;
        }

        std::cout << "Успешно: прочитано " << names.size() << " ФИО." << std::endl;

        // Шаг 2: Проверяем корректность всех ФИО
        std::cout << "Шаг 2: Проверка корректности ФИО..." << std::endl;
        int validCount = 0;
        for (const auto& name : names) {
            if (NameProcessor::isValidFormat(name)) {
                validCount++;
            }
        }

        std::cout << "Результат проверки: " << validCount << " корректных ФИО из " << names.size() << std::endl;

        // Шаг 3: Записываем результаты в файл
        std::cout << "Шаг 3: Запись результатов в output.txt..." << std::endl;
        NameProcessor::writeToFile("output.txt", names);

        std::cout << "==========================================" << std::endl;
        std::cout << "Обработка завершена успешно!" << std::endl;
        std::cout << "Результаты сохранены в файл output.txt" << std::endl;
        std::cout << "==========================================" << std::endl;

    }
    catch (const std::exception& e) {
        // Обработка непредвиденных ошибок
        std::cerr << "==========================================" << std::endl;
        std::cerr << "Произошла непредвиденная ошибка: " << e.what() << std::endl;
        std::cerr << "Программа завершена аварийно." << std::endl;
        std::cerr << "==========================================" << std::endl;
        return 1;
    }

    return 0;
}