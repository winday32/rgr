#ifndef UTF8_UTILS_HPP
#define UTF8_UTILS_HPP

#include <string>
#include <locale>
#include <codecvt>

inline std::string wstring_to_string(const std::wstring& wstr) {
    std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
    return conv.to_bytes(wstr);
}

inline std::wstring string_to_wstring(const std::string& str) {
    std::wstring_convert<std::codecvt_utf8<wchar_t>> conv;
    return conv.from_bytes(str);
}

#endif
