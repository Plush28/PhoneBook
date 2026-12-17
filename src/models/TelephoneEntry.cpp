#include "TelephoneEntry.h"
#include "../validation/InputChecker.h"
using namespace std;

TelephoneEntry::TelephoneEntry() : valid(false), phoneType("home") {}

TelephoneEntry::TelephoneEntry(const string& raw, const string& type)
    : phoneType(InputChecker::cleanTrim(type)) {
    setNumber(raw);
}

void TelephoneEntry::setNumber(const string& raw) {
    rawNumber = InputChecker::cleanTrim(raw);
    valid = InputChecker::checkPhone(rawNumber);
    formattedNumber = valid ? InputChecker::formatPhone(rawNumber) : "";
}

string TelephoneEntry::getFormatted() const { return formattedNumber; }
string TelephoneEntry::getRaw() const { return rawNumber; }
string TelephoneEntry::getType() const { return phoneType; }
void TelephoneEntry::setType(const string& type) { phoneType = type; }
bool TelephoneEntry::isValid() const { return valid; }