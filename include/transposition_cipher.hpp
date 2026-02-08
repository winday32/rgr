#ifndef TRANSPOSITION_CIPHER_HPP
#define TRANSPOSITION_CIPHER_HPP

#include <string>
#include <vector>

class TranspositionCipher {
public:
    static std::wstring encrypt(const std::wstring& text, int columns);
    static std::wstring decrypt(const std::wstring& cipherText, int columns);
};

#endif
