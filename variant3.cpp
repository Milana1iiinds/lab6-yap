#include <iostream>
#include <string>
#include <vector>
#include <windows.h>
std::string trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}
std::vector<std::string> splitIntoSentences(const std::string& text) {
    std::vector<std::string> sentences;
    std::string current = "";
    for (char c : text) {
        current += c;
        if (c == '.' || c == '?' || c == '!') {
            std::string clean = trim(current);
            if (!clean.empty()) {
                sentences.push_back(clean);
            }
            current = "";
        }
    }
    std::string rest = trim(current);
    if (!rest.empty()) {
        sentences.push_back(rest);
    }
    return sentences;
}
int main() {
    SetConsoleOutputCP(1251);
    std::vector<std::string> tests = {
        "Привет. Это третье предложение! А это четвертое.",
        "Текст без точки в конце",
        "   . ?? !!  ", 
        ""              
    };
    for (size_t i = 0; i < tests.size(); ++i) {
        std::cout << "--- Тест " << i + 1 << " ---\n";
        std::cout << "Исходный текст: \"" << tests[i] << "\"\n";

        auto sentences = splitIntoSentences(tests[i]);
        if (sentences.empty()) {
            std::cout << "Предложений нет.\n";
        }
        else {
            std::cout << "Предложения:\n";
            for (const auto& s : sentences) {
                std::cout << "  " << s << "\n";
            }
        }
        std::cout << "\n";
    }
    return 0;
}