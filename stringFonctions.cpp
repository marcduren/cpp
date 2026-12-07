#include "stringFonctions.h"

#include <algorithm>
#include <cstddef>

namespace {

const char* const kWhitespace = " \t\n\r\f\v";

// Décodage UTF-8 -> points de code. Octet invalide => U+FFFD (jamais d'UB).
std::u32string utf8_decode(const std::string& s) {
    std::u32string out;
    out.reserve(s.size());
    for (std::size_t i = 0; i < s.size();) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        char32_t cp;
        std::size_t n;
        if (c < 0x80)              { cp = c;        n = 1; }
        else if ((c & 0xE0) == 0xC0) { cp = c & 0x1F; n = 2; }
        else if ((c & 0xF0) == 0xE0) { cp = c & 0x0F; n = 3; }
        else if ((c & 0xF8) == 0xF0) { cp = c & 0x07; n = 4; }
        else { out += U'�'; ++i; continue; }

        if (i + n > s.size()) { out += U'�'; ++i; continue; }
        bool ok = true;
        for (std::size_t k = 1; k < n; ++k) {
            unsigned char cc = static_cast<unsigned char>(s[i + k]);
            if ((cc & 0xC0) != 0x80) { ok = false; break; }
            cp = (cp << 6) | (cc & 0x3F);
        }
        if (!ok) { out += U'�'; ++i; continue; }
        out += cp;
        i += n;
    }
    return out;
}

void utf8_append(std::string& out, char32_t cp) {
    if (cp < 0x80) {
        out += static_cast<char>(cp);
    } else if (cp < 0x800) {
        out += static_cast<char>(0xC0 | (cp >> 6));
        out += static_cast<char>(0x80 | (cp & 0x3F));
    } else if (cp < 0x10000) {
        out += static_cast<char>(0xE0 | (cp >> 12));
        out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (cp & 0x3F));
    } else {
        out += static_cast<char>(0xF0 | (cp >> 18));
        out += static_cast<char>(0x80 | ((cp >> 12) & 0x3F));
        out += static_cast<char>(0x80 | ((cp >> 6) & 0x3F));
        out += static_cast<char>(0x80 | (cp & 0x3F));
    }
}

char32_t upper_cp(char32_t c) {
    if (c < 0x80) return (c >= U'a' && c <= U'z') ? c - 0x20 : c;
    if (c >= 0xE0 && c <= 0xFE && c != 0xF7) return c - 0x20; // à..þ
    if (c == 0xFF)  return 0x178;                              // ÿ -> Ÿ
    if (c == 0x153) return 0x152;                              // œ -> Œ
    return c;
}

} // namespace

std::string ltrim(const std::string& str) {
    std::size_t first = str.find_first_not_of(kWhitespace);
    return first == std::string::npos ? std::string() : str.substr(first);
}

std::string rtrim(const std::string& str) {
    std::size_t last = str.find_last_not_of(kWhitespace);
    return last == std::string::npos ? std::string() : str.substr(0, last + 1);
}

std::string trim(const std::string& str) {
    std::size_t first = str.find_first_not_of(kWhitespace);
    if (first == std::string::npos) return std::string();
    std::size_t last = str.find_last_not_of(kWhitespace);
    return str.substr(first, last - first + 1);
}

std::vector<std::string> splitString(const std::string& str, char splitter) {
    std::vector<std::string> result;
    std::string current;
    for (char c : str) {
        if (c == splitter) {
            if (!current.empty()) {
                result.push_back(std::move(current));
                current.clear();
            }
        } else {
            current += c;
        }
    }
    if (!current.empty()) result.push_back(std::move(current));
    return result;
}

std::vector<std::string> Explode(const std::string& s, char delim) {
    std::vector<std::string> result;
    std::size_t start = 0;
    while (start <= s.size()) {
        std::size_t end = s.find(delim, start);
        if (end == std::string::npos) end = s.size();
        // même comportement que getline : pas de champ final vide
        if (!(end == s.size() && start == s.size()))
            result.emplace_back(s, start, end - start);
        start = end + 1;
    }
    return result;
}

std::string ReplaceString(std::string subject, const std::string& search,
                          const std::string& replace) {
    if (search.empty()) return subject; // évite la boucle infinie
    std::size_t pos = 0;
    while ((pos = subject.find(search, pos)) != std::string::npos) {
        subject.replace(pos, search.length(), replace);
        pos += replace.length();
    }
    return subject;
}

std::string to_uppercase(const std::string& str) {
    std::string result = str;
    for (char& c : result)
        if (c >= 'a' && c <= 'z') c = static_cast<char>(c - 'a' + 'A');
    return result;
}

std::string to_uppercase_utf8(const std::string& utf8) {
    std::string out;
    out.reserve(utf8.size());
    for (char32_t cp : utf8_decode(utf8)) utf8_append(out, upper_cp(cp));
    return out;
}

std::string utf8_to_latin1(const std::string& utf8_str) {
    std::string out;
    out.reserve(utf8_str.size());
    for (char32_t cp : utf8_decode(utf8_str))
        out += (cp <= 0xFF) ? static_cast<char>(cp) : '.';
    return out;
}

std::string UTF8toISO8859_1(const char* in) {
    return in ? utf8_to_latin1(in) : std::string();
}
