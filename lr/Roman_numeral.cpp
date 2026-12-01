#include <iostream>
#include <string>
#include <windows.h>
#include <sstream>
#include <cctype>
#include <re2/re2.h>
#include <algorithm>
#include <regex>

std::string toUtf8(const std::string& text) {
    if (text.empty()) {
        return "";
    }

    int wideSize = MultiByteToWideChar(
        1251, 0, text.data(),
        static_cast<int>(text.size()), nullptr, 0
    );

    std::wstring wide(wideSize, L'\0');

    MultiByteToWideChar(
        1251, 0, text.data(),
        static_cast<int>(text.size()),
        wide.data(), wideSize
    );

    int utf8Size = WideCharToMultiByte(
        CP_UTF8, 0, wide.data(), wideSize,
        nullptr, 0, nullptr, nullptr
    );

    std::string result(utf8Size, '\0');

    WideCharToMultiByte(
        CP_UTF8, 0, wide.data(), wideSize,
        result.data(), utf8Size, nullptr, nullptr
    );

    return result;
}

bool equalsIgnoreCase(const std::string& first,
    const std::string& second) {
    RE2::Options options;
    options.set_case_sensitive(false);

    RE2 pattern(RE2::QuoteMeta(toUtf8(second)), options);

    return RE2::FullMatch(toUtf8(first), pattern);
}

std::string convertToRoman(int number) {
	const int values[] = { 1000, 900, 500, 400, 100, 90, 50, 40, 10, 9, 5, 4, 1 };
	const std::string symbols[] = { "M", "CM", "D", "CD", "C", "XC", "L", "XL", "X", "IX", "V", "IV", "I" };

	std::string result;

	for (int i = 0; i < 13; ++i) {
		while (number >= values[i]) {
			result += symbols[i];
			number -= values[i];
		}
	}
	return result;
}

int convertToArabic(const std::string& roman) {
    const int values[] = {
        1000, 900, 500, 400, 100, 90, 50,
        40, 10, 9, 5, 4, 1
    };

    const std::string symbols[] = {
        "M", "CM", "D", "CD", "C", "XC", "L",
        "XL", "X", "IX", "V", "IV", "I"
    };

    if (roman.empty()) {
        return -1;
    }

    int result = 0;
    size_t i = 0;

    while (i < roman.length()) {
        bool matched = false;

        for (int j = 0; j < 13; ++j) {
            if (equalsIgnoreCase(
                roman.substr(i, symbols[j].length()),
                symbols[j])) {

                result += values[j];

                if (result > 3999) {
                    return -1;
                }

                i += symbols[j].length();
                matched = true;
                break;
            }
        }

        if (!matched) {
            return -1;
        }
    }

    if (result < 1 || result > 3999 ||
        !equalsIgnoreCase(convertToRoman(result), roman)) {
        return -1;
    }

	return result;
}

bool isValidRoman(const std::string& roman)
{
    if (roman.empty())
        return false;

    std::string s = roman;

    // Перетворення всіх символів на великі літери
    std::transform(s.begin(), s.end(), s.begin(),
        [](unsigned char c) {
            return static_cast<char>(std::toupper(c));
        });

    // Перевірка допустимих символів
    for (char c : s)
    {
        if (c != 'I' && c != 'V' && c != 'X' &&
            c != 'L' && c != 'C' && c != 'D' && c != 'M')
            return false;
    }

    // Канонічний шаблон римського запису від 1 до 3999
    const std::string pattern =
        "^M{0,3}(CM|CD|D?C{0,3})(XC|XL|L?X{0,3})(IX|IV|V?I{0,3})$";

    // Перевірка відповідності шаблону
    static const std::regex romanRegex(pattern);

    return std::regex_match(s, romanRegex);
}



int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    std::string input;
    int choice;

    std::cout << "Оберіть напрямок перетворення:\n";
    std::cout << "1. Арабське число в римське\n";
    std::cout << "2. Римське число в арабське\n";
    std::cout << "\nВаш вибір: ";

    std::getline(std::cin, input);
    std::istringstream menuStream(input);
    char extra;

    if (!(menuStream >> choice) || (menuStream >> extra) ||
        (choice != 1 && choice != 2)) {
        std::cout << "Помилка: оберіть пункт 1 або 2.\n";
        return 1;
    }

    if (choice == 1) {
        int number;

        std::cout << "Введіть арабське число: ";
        std::getline(std::cin, input);

        std::istringstream numberStream(input);

        if (!(numberStream >> number) || (numberStream >> extra)) {
            std::cout << "Помилка: введіть ціле число.\n";
            return 1;
        }

        if (number < 1 || number > 3999) {
            std::cout << "Помилка: число має бути від 1 до 3999.\n";
            return 1;
        }

        std::cout << "Римське число: "
            << convertToRoman(number) << '\n';
    }
    else {
        std::string roman;

        std::cout << "Введіть римське число: ";
        std::getline(std::cin, roman);

        if (!isValidRoman(roman)) {
            std::cout << "Помилка: некоректний римський запис.\n";
            return 1;
        }

        std::cout << "Арабське число: "
            << convertToArabic(roman) << '\n';
    }

    return 0;
}
