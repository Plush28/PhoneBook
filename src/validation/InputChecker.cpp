#include "InputChecker.h"
#include <cctype>
#include <chrono>
#include <ctime>
#include <regex>
using namespace std;

string InputChecker::trim(const string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    if (start == string::npos) return "";
    size_t end = s.find_last_not_of(" \t\r\n");
    return s.substr(start, end - start + 1);
}

string InputChecker::cleanTrim(const string& s) {
    return trim(s);
}

bool InputChecker::checkName(const string& name) {
    string t = trim(name);
    if (t.empty()) return false;
    if (t.front() == '-' || t.back() == '-') return false;

    unsigned char first = static_cast<unsigned char>(t.front());
    bool startsWithLetter = (first >= 'A' && first <= 'Z') ||
                            (first >= 'a' && first <= 'z') ||
                            (first >= 128); // кириллица UTF-8
    if (!startsWithLetter) return false;

    for (unsigned char c : t) {
        bool isLetter = (c >= 'A' && c <= 'Z') ||
                        (c >= 'a' && c <= 'z') ||
                        (c >= 128);
        bool isDigit = (c >= '0' && c <= '9');
        bool isDashOrSpace = (c == '-' || c == ' ');
        if (!isLetter && !isDigit && !isDashOrSpace) return false;
    }
    return true;
}

bool InputChecker::checkEmail(const string& email) {
    string cleaned = trim(email);
    size_t atPos = cleaned.find('@');
    if (atPos == string::npos || cleaned.find('@', atPos + 1) != string::npos)
        return false;
    string beforeAt = trim(cleaned.substr(0, atPos));
    string afterAt = trim(cleaned.substr(atPos + 1));
    if (beforeAt.empty() || afterAt.empty()) return false;
    string normalized = beforeAt + "@" + afterAt;
    regex pattern(R"(^[A-Za-z0-9]+@[A-Za-z0-9]+(\.[A-Za-z0-9]+)*$)");
    return regex_match(normalized, pattern);
}

bool InputChecker::checkDate(int day, int month, int year) {
    if (month < 1 || month > 12) return false;
    if (day < 1 || day > 31) return false;
    if (year < 1900) return false;
    if (day > daysInMonth(month, year)) return false;

    auto now = chrono::system_clock::now();
    time_t nowTime = chrono::system_clock::to_time_t(now);
    tm localTm{};
#if defined(_WIN32)
    localtime_s(&localTm, &nowTime);
#else
    localtime_r(&nowTime, &localTm);
#endif
    int curYear = localTm.tm_year + 1900;
    int curMonth = localTm.tm_mon + 1;
    int curDay = localTm.tm_mday;

    if (year != curYear) return year < curYear;
    if (month != curMonth) return month < curMonth;
    return day < curDay;
}

bool InputChecker::checkPhone(const string& phone) {
    string t = trim(phone);
    regex pattern(R"(^(\+7|8)(\(\d{3}\)|\d{3})(\d{7}|\d{3}-\d{2}-\d{2})$)");
    return regex_match(t, pattern);
}

string InputChecker::formatPhone(const string& phone) {
    string digits;
    for (unsigned char c : phone) {
        if (isdigit(c)) digits.push_back(static_cast<char>(c));
    }
    if (digits.size() == 11 && (digits[0] == '7' || digits[0] == '8'))
        return "+7" + digits.substr(1);
    if (digits.size() == 10)
        return "+7" + digits;
    return "";
}

bool InputChecker::isLeapYear(int year) {
    return (year % 4 == 0 && year % 100 != 0) || (year % 400 == 0);
}

int InputChecker::daysInMonth(int month, int year) {
    int days[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    if (month == 2 && isLeapYear(year)) return 29;
    return days[month - 1];
}

bool InputChecker::checkPhoneType(const string& type) {
    string t = trim(type);
    return t == "рабочий" || t == "домашний" || t == "служебный";
}