#ifndef KEYWORD_CIPHER_HPP
#define KEYWORD_CIPHER_HPP

#include <string>

class KeywordCipher {
private:
    static std::wstring generateAlphabet(const std::wstring& keyword);
    
public:
    static std::wstring encrypt(const std::wstring& text, const std::wstring& keyword);
    static std::wstring decrypt(const std::wstring& cipherText, const std::wstring& keyword);
};

#endif
