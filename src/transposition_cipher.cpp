#include "transposition_cipher.hpp"
#include <algorithm>
#include <locale>
#include <sstream>
#include <vector>

std::wstring TranspositionCipher::encrypt(const std::wstring& text, int columns) {
    if (columns <= 0) return L"";
    
    // Удаляем пробелы из входного текста
    std::wstring cleanText;
    for (wchar_t ch : text) {
        if (ch != L' ' && ch != L'\n' && ch != L'\r') {
            cleanText += ch;
        }
    }
    
    size_t textLen = cleanText.length();
    size_t rows = (textLen + columns - 1) / columns;  // Округление вверх
    
    // Создаем матрицу rows x columns
    std::vector<std::vector<wchar_t>> matrix(rows, std::vector<wchar_t>(columns, L' '));
    
    // Записываем текст по строкам
    for (size_t i = 0; i < textLen; ++i) {
        size_t row = i / columns;
        size_t col = i % columns;
        matrix[row][col] = cleanText[i];
    }
    
    // Читаем по столбцам
    std::wstring result;
    for (int col = 0; col < columns; ++col) {
        for (size_t row = 0; row < rows; ++row) {
            // Добавляем только если символ не пробел
            if (matrix[row][col] != L' ') {
                result += matrix[row][col];
            }
        }
    }
    
    return result;
}

std::wstring TranspositionCipher::decrypt(const std::wstring& cipherText, int columns) {
    if (columns <= 0) return L"";
    
    // Сначала удаляем все пробелы из шифротекста
    std::wstring cleanText;
    for (wchar_t ch : cipherText) {
        if (ch != L' ' && ch != L'\n' && ch != L'\r') {
            cleanText += ch;
        }
    }
    
    size_t textLen = cleanText.length();
    size_t rows = (textLen + columns - 1) / columns;
    
    // Вычисляем, сколько символов в последнем столбце
    size_t fullCols = textLen % columns;
    if (fullCols == 0) fullCols = columns;
    
    // Создаем матрицу для дешифрования
    std::vector<std::vector<wchar_t>> matrix(rows, std::vector<wchar_t>(columns, L' '));
    
    // Заполняем матрицу по столбцам
    size_t index = 0;
    
    for (size_t col = 0; col < columns; ++col) {
        // Количество строк в текущем столбце
        size_t rowsInCol = rows;
        if (col >= fullCols && fullCols != columns) {
            rowsInCol = rows - 1;
        }
        
        for (size_t row = 0; row < rowsInCol; ++row) {
            if (index < textLen) {
                matrix[row][col] = cleanText[index++];
            }
        }
    }
    
    // Читаем по строкам
    std::wstring result;
    for (size_t row = 0; row < rows; ++row) {
        for (size_t col = 0; col < columns; ++col) {
            if (matrix[row][col] != L' ') {
                result += matrix[row][col];
            }
        }
    }
    
    return result;
}
