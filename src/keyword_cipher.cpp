#include "keyword_cipher.hpp"
#include <locale>
#include <set>
#include <algorithm>

std::wstring KeywordCipher::generateAlphabet(const std::wstring& keyword) {
    std::wstring alphabet = L"";
    std::set<wchar_t> usedChars;
    
    // Добавляем буквы ключевого слова (уникальные)
    for (wchar_t ch : keyword) {
        wchar_t upperCh = std::towupper(ch);
        if (upperCh >= L'А' && upperCh <= L'Я') {
            if (usedChars.find(upperCh) == usedChars.end()) {
                alphabet += upperCh;
                usedChars.insert(upperCh);
            }
        } else if (upperCh >= L'A' && upperCh <= L'Z') {
            if (usedChars.find(upperCh) == usedChars.end()) {
                alphabet += upperCh;
                usedChars.insert(upperCh);
            }
        }
    }
    
    // Добавляем оставшиеся русские буквы
    for (wchar_t ch = L'А'; ch <= L'Я'; ++ch) {
        if (usedChars.find(ch) == usedChars.end()) {
            alphabet += ch;
            usedChars.insert(ch);
        }
    }
    
    // Добавляем оставшиеся английские буквы
    for (wchar_t ch = L'A'; ch <= L'Z'; ++ch) {
        if (usedChars.find(ch) == usedChars.end()) {
            alphabet += ch;
            usedChars.insert(ch);
        }
    }
    
    // Добавляем цифры
    for (wchar_t ch = L'0'; ch <= L'9'; ++ch) {
        alphabet += ch;
    }
    
    return alphabet;
}

std::wstring KeywordCipher::encrypt(const std::wstring& text, const std::wstring& keyword) {
    if (keyword.empty()) return text;
    
    std::wstring customAlphabet = generateAlphabet(keyword);
    std::wstring standardAlphabet = L"АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    
    std::wstring result;
    
    for (wchar_t ch : text) {
        wchar_t upperCh = std::towupper(ch);
        size_t pos = standardAlphabet.find(upperCh);
        
        if (pos != std::wstring::npos) {
            wchar_t encryptedChar = customAlphabet[pos];
            // Сохраняем регистр
            if (std::iswlower(ch)) {
                result += std::towlower(encryptedChar);
            } else {
                result += encryptedChar;
            }
        } else {
            result += ch; // Оставляем символы, которых нет в алфавите
        }
    }
    
    return result;
}

std::wstring KeywordCipher::decrypt(const std::wstring& cipherText, const std::wstring& keyword) {
    if (keyword.empty()) return cipherText;
    
    std::wstring customAlphabet = generateAlphabet(keyword);
    std::wstring standardAlphabet = L"АБВГДЕЖЗИЙКЛМНОПРСТУФХЦЧШЩЪЫЬЭЮЯABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
    
    std::wstring result;
    
    for (wchar_t ch : cipherText) {
        wchar_t upperCh = std::towupper(ch);
        size_t pos = customAlphabet.find(upperCh);
        
        if (pos != std::wstring::npos) {
            wchar_t decryptedChar = standardAlphabet[pos];
            // Сохраняем регистр
            if (std::iswlower(ch)) {
                result += std::towlower(decryptedChar);
            } else {
                result += decryptedChar;
            }
        } else {
            result += ch; // Оставляем символы, которых нет в алфавите
        }
    }
    
    return result;
}
