#pragma once
#include <string>
#include <vector>

std::string trim(const std::string& str);
std::string ltrim(const std::string& str);
std::string rtrim(const std::string& str);

// Ignore les champs vides
std::vector<std::string> splitString(const std::string& str, char splitter);
// Conserve les champs vides (sauf le dernier, comportement de getline)
std::vector<std::string> Explode(const std::string& s, char delim);

std::string ReplaceString(std::string subject, const std::string& search,
                          const std::string& replace);

std::string to_uppercase(const std::string& str);       // ASCII uniquement
std::string to_uppercase_utf8(const std::string& utf8); // ASCII + latin-1 + oe

std::string utf8_to_latin1(const std::string& utf8_str);
std::string UTF8toISO8859_1(const char* in);
