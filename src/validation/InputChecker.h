#pragma once
#include <string>
using namespace std;

class InputChecker {
public:
    static bool checkName(const string& name);
    static bool checkEmail(const string& email);
    static bool checkDate(int day, int month, int year);
    static bool checkPhone(const string& phone);
    static bool checkPhoneType(const string& type);
    static string formatPhone(const string& phone);
    static string cleanTrim(const string& s);

private:
    static string trim(const string& s);
    static bool isLeapYear(int year);
    static int daysInMonth(int month, int year);
};