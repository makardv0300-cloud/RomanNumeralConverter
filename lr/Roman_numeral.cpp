#include <iostream>
#include <string>
#include <windows.h>
#include <sstream>
#include <cctype>
#include <re2/re2.h>
#include <vector>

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

    // Перетворення літер у верхній регістр
    for (char& c : s)
    {
        if (!std::isalpha(static_cast<unsigned char>(c)))
            return false;

        c = static_cast<char>(
            std::toupper(static_cast<unsigned char>(c))
            );

        if (c != 'I' && c != 'V' && c != 'X' &&
            c != 'L' && c != 'C' && c != 'D' && c != 'M')
            return false;
    }

    int prev = 0;
    int repeatCount = 0;
    char lastChar = '\0';

    for (size_t i = 0; i < s.size(); ++i)
    {
        int value = 0;

        switch (s[i])
        {
        case 'I': value = 1; break;
        case 'V': value = 5; break;
        case 'X': value = 10; break;
        case 'L': value = 50; break;
        case 'C': value = 100; break;
        case 'D': value = 500; break;
        case 'M': value = 1000; break;
        }

        if (s[i] == lastChar)
            repeatCount++;
        else
            repeatCount = 1;

        if (repeatCount > 3)
            return false;

        // V, L та D не можуть повторюватися
        if ((s[i] == 'V' || s[i] == 'L' || s[i] == 'D')
            && repeatCount > 1)
            return false;

        // Перевірка віднімальних комбінацій
        if (i > 0 && value > prev)
        {
            if (!((prev == 1 && (value == 5 || value == 10)) ||
                (prev == 10 && (value == 50 || value == 100)) ||
                (prev == 100 && (value == 500 || value == 1000))))
                return false;

            // Перед віднімальною комбінацією
            // не може бути ще одного такого самого символу
            if (i >= 2 && s[i - 2] == s[i - 1])
                return false;
        }

        prev = value;
        lastChar = s[i];
    }

    // Перевірка порядку символів
    for (size_t i = 1; i < s.size(); ++i)
    {
        int current = 0;
        int previous = 0;

        switch (s[i])
        {
        case 'I': current = 1; break;
        case 'V': current = 5; break;
        case 'X': current = 10; break;
        case 'L': current = 50; break;
        case 'C': current = 100; break;
        case 'D': current = 500; break;
        case 'M': current = 1000; break;
        }

        switch (s[i - 1])
        {
        case 'I': previous = 1; break;
        case 'V': previous = 5; break;
        case 'X': previous = 10; break;
        case 'L': previous = 50; break;
        case 'C': previous = 100; break;
        case 'D': previous = 500; break;
        case 'M': previous = 1000; break;
        }

        if (current > previous &&
            !(previous == 1 || previous == 10 || previous == 100))
            return false;
    }

    // Перевірка максимальної кількості символів
    if (s.size() > 15)
        return false;

    // Перевірка канонічності всього римського запису
    int number = convertToArabic(s);

    if (number < 1 || number > 3999)
        return false;

    return equalsIgnoreCase(convertToRoman(number), s);
}


std::string process(int choice, const std::string& input) {
    if (choice == 1) {
        int number;
        char extra;

        std::istringstream numberStream(input);

        if (!(numberStream >> number) || (numberStream >> extra)) {
            return "Помилка: введіть ціле число.";
        }

        if (number < 1 || number > 3999) {
            return "Помилка: число має бути від 1 до 3999.";
        }

        return "Римське число: " + convertToRoman(number);
    }

    if (choice == 2) {
        if (!isValidRoman(input)) {
            return "Помилка: некоректний римський запис.";
        }

        return "Арабське число: " +
            std::to_string(convertToArabic(input));
    }

    return "Помилка: оберіть пункт 1 або 2.";
}

struct TestCase {
    int choice;
    std::string input;
    std::string expected;
};

int runTests() {
    std::vector<TestCase> cases = {
        {1, "1", "Римське число: I"},
        {1, "3999", "Римське число: MMMCMXCIX"},
        {2, "", "Помилка: некоректний римський запис."},
        {1, "1994", "Римське число: MCMXCIV"},
        {1, "0", "Помилка: число має бути від 1 до 3999."},
        {1, "4000", "Помилка: число має бути від 1 до 3999."},
        {1, "-1", "Помилка: число має бути від 1 до 3999."},
        {2, "XIV", "Арабське число: 14"},
        {2, "xiv", "Арабське число: 14"},
        {2, "XiV", "Арабське число: 14"},
        {2, "IIII", "Помилка: некоректний римський запис."},
        {2, "IXIX", "Помилка: некоректний римський запис."}
    };

    int passed = 0;

    for (const TestCase& c : cases) {
        std::string actual = process(c.choice, c.input);
        bool ok = (actual == c.expected);

        if (ok) {
            passed++;
        }

        std::cout << (ok ? "ЗБІГ" : "ПОМИЛКА") << '\n'
            << "Режим: " << c.choice << '\n'
            << "Вхід: \"" << c.input << "\"\n"
            << "Очікується: " << c.expected << '\n'
            << "Фактично: " << actual << "\n\n";
    }

    int failed = static_cast<int>(cases.size()) - passed;

    std::cout << "Пройшло " << passed
        << " з " << cases.size() << '\n';

    std::cout << "Не пройшло: " << failed << '\n';

    return failed;
}

int main(int argc, char* argv[]) {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);

    if (argc > 1 && std::string(argv[1]) == "--test") {
        return runTests();
    }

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
        std::cout << "Введіть арабське число: ";
    }
    else {
        std::cout << "Введіть римське число: ";
    }

    std::getline(std::cin, input);

    std::string result = process(choice, input);
    std::cout << result << '\n';

    return result.find("Помилка:") == 0 ? 1 : 0;
}
