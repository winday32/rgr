cmake_minimum_required(VERSION 3.10)
project(CiphersProject)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

# Настройка для поддержки UTF-8
if(MSVC)
    add_compile_options(/utf-8)
else()
    add_compile_options(-std=c++17 -Wall -Wextra)
endif()

# Исходные файлы
set(SOURCES
    src/morse_cipher.cpp
    src/transposition_cipher.cpp
    src/keyword_cipher.cpp
    main.cpp
)

# Заголовочные файлы
include_directories(include)

# Создание исполняемого файла
add_executable(ciphers ${SOURCES})

# Для Linux может потребоваться линковка
if(UNIX AND NOT APPLE)
    target_link_libraries(ciphers)
endif()
