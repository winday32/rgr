#ifndef MORSE_CIPHER_HPP
#define MORSE_CIPHER_HPP

#include <string>
#include <map>
#include <vector>

class MorseCipher {
private:
    static const std::map<wchar_t, std::wstring> morseCodeMap;
    static const std::map<std::wstring, wchar_t> reverseMorseMap;
    
    static std::map<std::wstring, wchar_t> createReverseMap();
    
public:
    static std::wstring encrypt(const std::wstring& text);
    static std::wstring decrypt(const std::wstring& morseText);
    static bool isValidMorseCharacter(wchar_t ch);
};

#endif
