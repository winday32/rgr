#include <iostream>
#include <locale>
#include <fstream>
#include <string>
#include <limits>
#include <codecvt>
#include <cstdlib>

#include "utf8_utils.hpp"
#include "morse_cipher.hpp"
#include "transposition_cipher.hpp"
#include "keyword_cipher.hpp"

using namespace std;

// Функции для работы с файлами
wstring readFromFile(const wstring& wfilename) {
    string filename = wstring_to_string(wfilename);
    ifstream file(filename, ios::binary);
    if (!file.is_open()) {
        wcout << L"Ошибка: не удалось открыть файл!" << endl;
        return L"";
    }
    
    // Читаем весь файл
    string content((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();
    
    // Преобразуем в wstring (UTF-8)
    return string_to_wstring(content);
}

bool writeToFile(const wstring& wfilename, const wstring& content) {
    string filename = wstring_to_string(wfilename);
    string content_str = wstring_to_string(content);
    
    ofstream file(filename, ios::binary);
    if (!file.is_open()) {
        wcout << L"Ошибка: не удалось создать файл!" << endl;
        return false;
    }
    
    file << content_str;
    file.close();
    return true;
}

// Меню для шифра Морзе
void morseMenu() {
    int operation, inputChoice, outputChoice;
    wstring text, result;
    
    wcout << L"\n=== Шифр Морзе ===" << endl;
    wcout << L"1. Шифровать" << endl;
    wcout << L"2. Дешифровать" << endl;
    wcout << L"Выберите операцию: ";
    wcin >> operation;
    wcin.ignore();
    
    if (operation != 1 && operation != 2) {
        wcout << L"Неверный выбор!" << endl;
        return;
    }
    
    wcout << L"\n1. Ввод с клавиатуры" << endl;
    wcout << L"2. Чтение из файла" << endl;
    wcout << L"Выберите способ ввода: ";
    wcin >> inputChoice;
    wcin.ignore();
    
    if (inputChoice == 1) {
        wcout << L"Введите текст: ";
        getline(wcin, text);
    } else if (inputChoice == 2) {
        wstring filename;
        wcout << L"Введите имя файла: ";
        getline(wcin, filename);
        text = readFromFile(filename);
        if (text.empty()) return;
    } else {
        wcout << L"Неверный выбор!" << endl;
        return;
    }
    
    if (operation == 1) {
        result = MorseCipher::encrypt(text);
        wcout << L"\nЗашифрованный текст (Морзе):\n" << result << endl;
    } else {
        // Проверка на корректность ввода Морзе
        bool valid = true;
        for (wchar_t ch : text) {
            if (!MorseCipher::isValidMorseCharacter(ch) && ch != L'\n' && ch != L'\r') {
                valid = false;
                break;
            }
        }
        if (!valid) {
            wcout << L"Ошибка: текст не является корректным кодом Морзе!" << endl;
            return;
        }
        result = MorseCipher::decrypt(text);
        wcout << L"\nДешифрованный текст:\n" << result << endl;
    }
    
    wcout << L"\n1. Вывод на экран" << endl;
    wcout << L"2. Сохранить в файл" << endl;
    wcout << L"Выберите способ вывода: ";
    wcin >> outputChoice;
    wcin.ignore();
    
    if (outputChoice == 2) {
        wstring filename;
        wcout << L"Введите имя файла для сохранения: ";
        getline(wcin, filename);
        if (writeToFile(filename, result)) {
            wcout << L"Результат сохранен в файл: " << filename << endl;
        }
    }
}

// Меню для шифра транспонирования
void transpositionMenu() {
    int operation, inputChoice, outputChoice, columns;
    wstring text, result;
    
    wcout << L"\n=== Шифр транспонирования ===" << endl;
    wcout << L"1. Шифровать" << endl;
    wcout << L"2. Дешифровать" << endl;
    wcout << L"Выберите операцию: ";
    wcin >> operation;
    wcin.ignore();
    
    if (operation != 1 && operation != 2) {
        wcout << L"Неверный выбор!" << endl;
        return;
    }
    
    wcout << L"\n1. Ввод с клавиатуры" << endl;
    wcout << L"2. Чтение из файла" << endl;
    wcout << L"Выберите способ ввода: ";
    wcin >> inputChoice;
    wcin.ignore();
    
    if (inputChoice == 1) {
        wcout << L"Введите текст: ";
        getline(wcin, text);
    } else if (inputChoice == 2) {
        wstring filename;
        wcout << L"Введите имя файла: ";
        getline(wcin, filename);
        text = readFromFile(filename);
        if (text.empty()) return;
    } else {
        wcout << L"Неверный выбор!" << endl;
        return;
    }
    
    wcout << L"Введите количество столбцов: ";
    wcin >> columns;
    wcin.ignore();
    
    if (columns <= 0) {
        wcout << L"Количество столбцов должно быть положительным числом!" << endl;
        return;
    }
    
    if (operation == 1) {
        result = TranspositionCipher::encrypt(text, columns);
        wcout << L"\nЗашифрованный текст:\n" << result << endl;
    } else {
        result = TranspositionCipher::decrypt(text, columns);
        wcout << L"\nДешифрованный текст:\n" << result << endl;
    }
    
    wcout << L"\n1. Вывод на экран" << endl;
    wcout << L"2. Сохранить в файл" << endl;
    wcout << L"Выберите способ вывода: ";
    wcin >> outputChoice;
    wcin.ignore();
    
    if (outputChoice == 2) {
        wstring filename;
        wcout << L"Введите имя файла для сохранения: ";
        getline(wcin, filename);
        if (writeToFile(filename, result)) {
            wcout << L"Результат сохранен в файл: " << filename << endl;
        }
    }
}

// Меню для шифра кодового слова
void keywordMenu() {
    int operation, inputChoice, outputChoice;
    wstring text, keyword, result;
    
    wcout << L"\n=== Шифр кодового слова ===" << endl;
    wcout << L"1. Шифровать" << endl;
    wcout << L"2. Дешифровать" << endl;
    wcout << L"Выберите операцию: ";
    wcin >> operation;
    wcin.ignore();
    
    if (operation != 1 && operation != 2) {
        wcout << L"Неверный выбор!" << endl;
        return;
    }
    
    wcout << L"\n1. Ввод с клавиатуры" << endl;
    wcout << L"2. Чтение из файла" << endl;
    wcout << L"Выберите способ ввода: ";
    wcin >> inputChoice;
    wcin.ignore();
    
    if (inputChoice == 1) {
        wcout << L"Введите текст: ";
        getline(wcin, text);
    } else if (inputChoice == 2) {
        wstring filename;
        wcout << L"Введите имя файла: ";
        getline(wcin, filename);
        text = readFromFile(filename);
        if (text.empty()) return;
    } else {
        wcout << L"Неверный выбор!" << endl;
        return;
    }
    
    wcout << L"Введите кодовое слово: ";
    getline(wcin, keyword);
    
    if (keyword.empty()) {
        wcout << L"Кодовое слово не может быть пустым!" << endl;
        return;
    }
    
    if (operation == 1) {
        result = KeywordCipher::encrypt(text, keyword);
        wcout << L"\nЗашифрованный текст:\n" << result << endl;
    } else {
        result = KeywordCipher::decrypt(text, keyword);
        wcout << L"\nДешифрованный текст:\n" << result << endl;
    }
    
    wcout << L"\n1. Вывод на экран" << endl;
    wcout << L"2. Сохранить в файл" << endl;
    wcout << L"Выберите способ вывода: ";
    wcin >> outputChoice;
    wcin.ignore();
    
    if (outputChoice == 2) {
        wstring filename;
        wcout << L"Введите имя файла для сохранения: ";
        getline(wcin, filename);
        if (writeToFile(filename, result)) {
            wcout << L"Результат сохранен в файл: " << filename << endl;
        }
    }
}

int main() {
    // Устанавливаем локаль для поддержки UTF-8 и русского языка
    setlocale(LC_ALL, "ru_RU.UTF-8");
    locale::global(locale("ru_RU.UTF-8"));
    wcout.imbue(locale());
    wcin.imbue(locale());
    
    int choice;
    
    wcout << L"=== Криптографическая программа ===" << endl;
    wcout << L"===================================" << endl;
    
    while (true) {
        wcout << L"\n=== ГЛАВНОЕ МЕНЮ ===" << endl;
        wcout << L"1. Шифр Морзе" << endl;
        wcout << L"2. Шифр транспонирования" << endl;
        wcout << L"3. Шифр кодового слова" << endl;
        wcout << L"0. Выход" << endl;
        wcout << L"Выберите шифр: ";
        
        if (!(wcin >> choice)) {
            wcin.clear();
            wcin.ignore(numeric_limits<streamsize>::max(), L'\n');
            wcout << L"Неверный ввод!" << endl;
            continue;
        }
        wcin.ignore();
        
        switch (choice) {
            case 1:
                morseMenu();
                break;
            case 2:
                transpositionMenu();
                break;
            case 3:
                keywordMenu();
                break;
            case 0:
                wcout << L"\nВыход из программы." << endl;
                return 0;
            default:
                wcout << L"Неверный выбор! Попробуйте снова." << endl;
        }
    }
    
    return 0;
}
