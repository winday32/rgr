#include "morse_cipher.hpp"
#include <locale>
#include <codecvt>
#include <algorithm>

const std::map<wchar_t, std::wstring> MorseCipher::morseCodeMap = {
    // Русские буквы
    {L'А', L".-"},    {L'Б', L"-..."},  {L'В', L".--"},   {L'Г', L"--."},
    {L'Д', L"-.."},   {L'Е', L"."},     {L'Ж', L"...-"},  {L'З', L"--.."},
    {L'И', L".."},    {L'Й', L".---"},  {L'К', L"-.-"},   {L'Л', L".-.."},
    {L'М', L"--"},    {L'Н', L"-."},    {L'О', L"---"},   {L'П', L".--."},
    {L'Р', L".-."},   {L'С', L"..."},   {L'Т', L"-"},     {L'У', L"..-"},
    {L'Ф', L"..-."},  {L'Х', L"...."},  {L'Ц', L"-.-."},  {L'Ч', L"---."},
    {L'Ш', L"----"},  {L'Щ', L"--.-"},  {L'Ъ', L".--.-."},{L'Ы', L"-.--"},
    {L'Ь', L"-..-"},  {L'Э', L"..-.."}, {L'Ю', L"..--"},  {L'Я', L".-.-"},
    {L'а', L".-"},    {L'б', L"-..."},  {L'в', L".--"},   {L'г', L"--."},
    {L'д', L"-.."},   {L'е', L"."},     {L'ж', L"...-"},  {L'з', L"--.."},
    {L'и', L".."},    {L'й', L".---"},  {L'к', L"-.-"},   {L'л', L".-.."},
    {L'м', L"--"},    {L'н', L"-."},    {L'о', L"---"},   {L'п', L".--."},
    {L'р', L".-."},   {L'с', L"..."},   {L'т', L"-"},     {L'у', L"..-"},
    {L'ф', L"..-."},  {L'х', L"...."},  {L'ц', L"-.-."},  {L'ч', L"---."},
    {L'ш', L"----"},  {L'щ', L"--.-"},  {L'ъ', L".--.-."},{L'ы', L"-.--"},
    {L'ь', L"-..-"},  {L'э', L"..-.."}, {L'ю', L"..--"},  {L'я', L".-.-"},
    
    // Английские буквы
    {L'A', L".-"},    {L'B', L"-..."},  {L'C', L"-.-."},  {L'D', L"-.."},
    {L'E', L"."},     {L'F', L"..-."},  {L'G', L"--."},   {L'H', L"...."},
    {L'I', L".."},    {L'J', L".---"},  {L'K', L"-.-"},   {L'L', L".-.."},
    {L'M', L"--"},    {L'N', L"-."},    {L'O', L"---"},   {L'P', L".--."},
    {L'Q', L"--.-"},  {L'R', L".-."},   {L'S', L"..."},   {L'T', L"-"},
    {L'U', L"..-"},   {L'V', L"...-"},  {L'W', L".--"},   {L'X', L"-..-"},
    {L'Y', L"-.--"},  {L'Z', L"--.."},
    {L'a', L".-"},    {L'b', L"-..."},  {L'c', L"-.-."},  {L'd', L"-.."},
    {L'e', L"."},     {L'f', L"..-."},  {L'g', L"--."},   {L'h', L"...."},
    {L'i', L".."},    {L'j', L".---"},  {L'k', L"-.-"},   {L'l', L".-.."},
    {L'm', L"--"},    {L'n', L"-."},    {L'o', L"---"},   {L'p', L".--."},
    {L'q', L"--.-"},  {L'r', L".-."},   {L's', L"..."},   {L't', L"-"},
    {L'u', L"..-"},   {L'v', L"...-"},  {L'w', L".--"},   {L'x', L"-..-"},
    {L'y', L"-.--"},  {L'z', L"--.."},
    
    // Цифры
    {L'0', L"-----"}, {L'1', L".----"}, {L'2', L"..---"}, {L'3', L"...--"},
    {L'4', L"....-"}, {L'5', L"....."}, {L'6', L"-...."}, {L'7', L"--..."},
    {L'8', L"---.."}, {L'9', L"----."},
    
    // Знаки препинания и специальные символы
    {L'.', L".-.-.-"}, {L',', L"--..--"}, {L'?', L"..--.."}, {L'!', L"-.-.--"},
    {L'/', L"-..-."},  {L'(', L"-.--."},  {L')', L"-.--.-"}, {L'&', L".-..."},
    {L':', L"---..."}, {L';', L"-.-.-."}, {L'=', L"-...-"},  {L'+', L".-.-."},
    {L'-', L"-....-"}, {L'_', L"..--.-"}, {L'"', L".-..-."}, {L'$', L"...-..-"},
    {L'@', L".--.-."}, {L' ', L"/"}
};

std::map<std::wstring, wchar_t> MorseCipher::createReverseMap() {
    std::map<std::wstring, wchar_t> reverseMap;
    for (const auto& pair : morseCodeMap) {
        reverseMap[pair.second] = pair.first;
    }
    return reverseMap;
}

const std::map<std::wstring, wchar_t> MorseCipher::reverseMorseMap = MorseCipher::createReverseMap();

std::wstring MorseCipher::encrypt(const std::wstring& text) {
    std::wstring result;
    
    for (size_t i = 0; i < text.length(); ++i) {
        wchar_t ch = text[i];
        
        auto it = morseCodeMap.find(ch);
        if (it != morseCodeMap.end()) {
            if (!result.empty() && result.back() != L' ') {
                result += L' ';
            }
            result += it->second;
        } else if (ch == L' ') {
            if (!result.empty() && result.back() != L'/') {
                result += L" / ";
            }
        }
    }
    
    return result;
}

std::wstring MorseCipher::decrypt(const std::wstring& morseText) {
    std::wstring result;
    std::wstring currentMorse;
    
    for (size_t i = 0; i < morseText.length(); ++i) {
        wchar_t ch = morseText[i];
        
        if (ch == L' ' || ch == L'/') {
            if (!currentMorse.empty()) {
                auto it = reverseMorseMap.find(currentMorse);
                if (it != reverseMorseMap.end()) {
                    result += it->second;
                }
                currentMorse.clear();
            }
            
            if (ch == L'/') {
                // Пропускаем пробелы после "/"
                while (i + 1 < morseText.length() && morseText[i + 1] == L' ') {
                    i++;
                }
                result += L' ';
            }
        } else if (ch == L'.' || ch == L'-') {
            currentMorse += ch;
        }
    }
    
    // Обработка последнего символа
    if (!currentMorse.empty()) {
        auto it = reverseMorseMap.find(currentMorse);
        if (it != reverseMorseMap.end()) {
            result += it->second;
        }
    }
    
    return result;
}

bool MorseCipher::isValidMorseCharacter(wchar_t ch) {
    return ch == L'.' || ch == L'-' || ch == L' ' || ch == L'/';
}
