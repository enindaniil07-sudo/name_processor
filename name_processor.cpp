#include "name_processor.h"
#include <fstream>
#include <sstream>
#include <algorithm>
#include <cstring>
#include <cctype>
#include <iostream>

using namespace NameUtils;

// Размер буфера для работы с C-строками
#define BUFFER_SIZE 256

//-----------------------------------------------------------------------------
// Реализация функции splitFullName
//-----------------------------------------------------------------------------
bool NameProcessor::splitFullName(const char* fullName,
    char* surname,
    char* name,
    char* patronymic) {
    // Проверка корректности входных указателей
    if (!fullName || !surname || !name || !patronymic) {
        std::cerr << "Ошибка: передан нулевой указатель в splitFullName" << std::endl;
        return false;
    }

    // Проверка что входная строка не пустая
    if (std::strlen(fullName) == 0) {
        std::cerr << "Ошибка: пустая строка в splitFullName" << std::endl;
        return false;
    }

    // Создаём копию строки для безопасной работы с strtok (strtok изменяет исходную строку)
    char buffer[BUFFER_SIZE];
    // Копируем не более BUFFER_SIZE-1 символов для избежания переполнения буфера
    std::strncpy(buffer, fullName, BUFFER_SIZE - 1);
    buffer[BUFFER_SIZE - 1] = '\0'; // Гарантируем нулевое завершение

    // Используем strtok для разделения строки по пробелам
    char* token = std::strtok(buffer, " ");
    int partCount = 0;

    // Обрабатываем все три части ФИО
    while (token != nullptr && partCount < 3) {
        switch (partCount) {
        case 0: // Первый токен - фамилия
            std::strncpy(surname, token, BUFFER_SIZE - 1);
            surname[BUFFER_SIZE - 1] = '\0';
            break;
        case 1: // Второй токен - имя
            std::strncpy(name, token, BUFFER_SIZE - 1);
            name[BUFFER_SIZE - 1] = '\0';
            break;
        case 2: // Третий токен - отчество
            std::strncpy(patronymic, token, BUFFER_SIZE - 1);
            patronymic[BUFFER_SIZE - 1] = '\0';
            break;
        }
        // Получаем следующий токен
        token = std::strtok(nullptr, " ");
        partCount++;
    }

    // Проверяем, что получили ровно три части (фамилия, имя, отчество)
    if (partCount != 3) {
        std::cerr << "Ошибка: ФИО должно содержать ровно 3 части, получено: "
            << partCount << std::endl;
        return false;
    }

    return true;
}

//-----------------------------------------------------------------------------
// Реализация функции getInitials
//-----------------------------------------------------------------------------
std::string NameProcessor::getInitials(const std::string& fullName) {
    // Буферы для хранения разделённых частей ФИО
    char surname[BUFFER_SIZE] = { 0 };
    char name[BUFFER_SIZE] = { 0 };
    char patronymic[BUFFER_SIZE] = { 0 };

    // Разделяем ФИО на части
    if (!splitFullName(fullName.c_str(), surname, name, patronymic)) {
        return "Неверный формат ФИО";
    }

    // Создаём строку с инициалами в формате "Фамилия И.О."
    std::stringstream ss;
    ss << surname << " " << name[0] << "." << patronymic[0] << ".";

    return ss.str();
}

//-----------------------------------------------------------------------------
// Реализация функции isValidFormat
//-----------------------------------------------------------------------------
bool NameProcessor::isValidFormat(const std::string& fullName) {
    // Проверяем, что строка не пустая
    if (fullName.empty()) {
        std::cerr << "Ошибка: пустое ФИО" << std::endl;
        return false;
    }

    // Буферы для хранения разделённых частей ФИО
    char surname[BUFFER_SIZE] = { 0 };
    char name[BUFFER_SIZE] = { 0 };
    char patronymic[BUFFER_SIZE] = { 0 };

    // Пытаемся разделить ФИО
    if (!splitFullName(fullName.c_str(), surname, name, patronymic)) {
        return false;
    }

    // Лямбда-функция для проверки что строка не пустая и не начинается с пробела
    auto isNotEmpty = [](const char* str) -> bool {
        return str &&
            std::strlen(str) > 0 &&
            !std::isspace(static_cast<unsigned char>(str[0]));
        };

    // Проверяем все три части
    bool valid = isNotEmpty(surname) && isNotEmpty(name) && isNotEmpty(patronymic);

    if (!valid) {
        std::cerr << "Ошибка: одна из частей ФИО пуста или начинается с пробела" << std::endl;
    }

    return valid;
}

//-----------------------------------------------------------------------------
// Реализация функции toShortFormat
//-----------------------------------------------------------------------------
std::string NameProcessor::toShortFormat(const std::string& fullName) {
    // Используем уже созданную функцию getInitials
    // так как формат "Фамилия И.О." совпадает с форматом инициалов
    return getInitials(fullName);
}

//-----------------------------------------------------------------------------
// Реализация функции sortBySurname
//-----------------------------------------------------------------------------
void NameProcessor::sortBySurname(std::vector<std::string>& names) {
    // Сортируем используя лямбда-функцию для сравнения
    std::sort(names.begin(), names.end(), [](const std::string& a, const std::string& b) {
        // Буферы для извлечения фамилий
        char surnameA[BUFFER_SIZE] = { 0 };
        char surnameB[BUFFER_SIZE] = { 0 };
        char tempName[BUFFER_SIZE], tempPatronymic[BUFFER_SIZE]; // Временные буферы для неиспользуемых частей

        // Извлекаем фамилии из обоих ФИО
        bool successA = splitFullName(a.c_str(), surnameA, tempName, tempPatronymic);
        bool successB = splitFullName(b.c_str(), surnameB, tempName, tempPatronymic);

        // Если не удалось извлечь фамилию, считаем строку "меньшей" для корректной сортировки
        if (!successA || !successB) {
            // Если обе фамилии не извлекаются, сравниваем исходные строки
            // Если только одна не извлекается, она считается "меньшей"
            if (!successA && !successB) return a < b;
            if (!successA) return true;
            if (!successB) return false;
        }

        // Сравниваем фамилии используя лексикографическое сравнение
        return std::strcmp(surnameA, surnameB) < 0;
        });
}

//-----------------------------------------------------------------------------
// Реализация функции readFromFile
//-----------------------------------------------------------------------------
std::vector<std::string> NameProcessor::readFromFile(const std::string& filename) {
    std::vector<std::string> names;

    // Открываем файл для чтения
    std::ifstream file(filename);

    // Проверяем успешность открытия файла
    if (!file.is_open()) {
        std::cerr << "Критическая ошибка: не удалось открыть файл " << filename << std::endl;
        std::cerr << "Убедитесь, что файл существует в текущей директории" << std::endl;
        return names; // Возвращаем пустой вектор
    }

    // Читаем количество записей из первой строки
    int count;
    file >> count;

    // Проверяем что количество записей неотрицательное
    if (count <= 0) {
        std::cerr << "Ошибка: неверное количество записей: " << count << std::endl;
        file.close();
        return names;
    }

    // Пропускаем символ новой строки после числа
    file.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

    std::cout << "Чтение " << count << " записей из файла..." << std::endl;

    // Читаем ФИО построчно
    std::string line;
    int successfullyRead = 0;

    for (int i = 0; i < count; ++i) {
        if (std::getline(file, line)) {
            // Убираем лишние пробелы в начале и конце строки
            size_t start = line.find_first_not_of(" \t\r\n");
            size_t end = line.find_last_not_of(" \t\r\n");

            if (start != std::string::npos && end != std::string::npos) {
                std::string trimmedLine = line.substr(start, end - start + 1);
                if (!trimmedLine.empty()) {
                    names.push_back(trimmedLine);
                    successfullyRead++;
                }
            }
        }
        else {
            std::cerr << "Предупреждение: достигнут конец файла раньше ожидания" << std::endl;
            break;
        }
    }

    file.close();

    std::cout << "Успешно прочитано " << successfullyRead << " из " << count << " записей" << std::endl;

    return names;
}

//-----------------------------------------------------------------------------
// Реализация функции writeToFile
//-----------------------------------------------------------------------------
void NameProcessor::writeToFile(const std::string& filename,
    const std::vector<std::string>& names) {
    // Открываем файл для записи
    // std::ios::out - режим записи
    // std::ios::trunc - очистить файл если он существует
    std::ofstream file(filename, std::ios::out | std::ios::trunc);

    // Проверяем успешность открытия файла
    if (!file.is_open()) {
        std::cerr << "Критическая ошибка: не удалось создать файл " << filename << std::endl;
        std::cerr << "Проверьте права доступа к директории" << std::endl;
        return;
    }

    std::cout << "Запись результатов в файл " << filename << "..." << std::endl;

    // Записываем заголовок
    file << "Обработка ФИО:\n\n";

    // Обрабатываем и записываем каждое ФИО
    for (size_t i = 0; i < names.size(); ++i) {
        const auto& fullName = names[i];

        // Записываем оригинальное ФИО с номером
        file << (i + 1) << ". " << fullName << "\n";

        // Проверяем корректность формата и выводим соответствующую информацию
        if (isValidFormat(fullName)) {
            file << "   Инициалы: " << getInitials(fullName) << "\n";
            file << "   Формат краткий: " << toShortFormat(fullName) << "\n";
        }
        else {
            file << "   ОШИБКА: Неверный формат ФИО\n";
        }

        file << "\n"; // Пустая строка между записями
    }

    // Создаём копию для сортировки (чтобы не изменять оригинальный вектор)
    std::vector<std::string> sortedNames = names;

    // Сортируем копию по фамилиям
    sortBySurname(sortedNames);

    // Записываем отсортированный список
    file << "Список по алфавиту:\n";
    for (const auto& name : sortedNames) {
        file << name << "\n";
    }

    file.close();

    std::cout << "Успешно записано " << names.size() << " записей в файл " << filename << std::endl;
}