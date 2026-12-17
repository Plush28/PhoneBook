#pragma once
#include <string>
using namespace std;

class TelephoneEntry {
public:
    TelephoneEntry();
    explicit TelephoneEntry(const string& raw, const string& type = "home");

    void setNumber(const string& raw);
    string getFormatted() const;
    string getRaw() const;
    string getType() const;
    void setType(const string& type);
    bool isValid() const;

private:
    string rawNumber;
    string formattedNumber;
    string phoneType;
    bool valid;
};