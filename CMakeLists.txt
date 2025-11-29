# Минимальная требуемая версия CMake
cmake_minimum_required(VERSION 3.10)

# Название проекта и используемый язык
project(NameProcessor VERSION 1.0 LANGUAGES CXX)

# Устанавливаем стандарт C++17
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)
set(CMAKE_CXX_EXTENSIONS OFF)

# Явно указываем пути к исходным файлам
set(SOURCES
    src/main.cpp
    src/name_processor.cpp
)

# Создаем исполняемый файл
add_executable(NameProcessor ${SOURCES})

# Указываем директории где искать заголовочные файлы
target_include_directories(NameProcessor 
    PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/src/include
)

# Настройки компилятора в зависимости от платформы
if(MSVC)
    # Для Visual Studio - используем add_compile_options вместо target_compile_options
    add_compile_options(/W4 /utf-8)
    add_definitions(-D_CRT_SECURE_NO_WARNINGS)
else()
    # Для GCC/Clang
    add_compile_options(-Wall -Wextra)
endif()

# Сообщение о успешной конфигурации
message(STATUS "Проект ${PROJECT_NAME} успешно сконфигурирован")
message(STATUS "Исполняемый файл будет создан в: ${CMAKE_BINARY_DIR}")