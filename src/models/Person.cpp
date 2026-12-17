#include "Person.h"
#include "../validation/InputChecker.h"
#include <sstream>
using namespace std;

Person::Person() : id(0), birthDay(0), birthMonth(0), birthYear(0) {}
Person::Person(int id) : id(id), birthDay(0), birthMonth(0), birthYear(0) {}

int Person::nextId() {
    static int counter = 1;
    return counter++;
}

void Person::setId(int id) { this->id = id; }
int Person::getId() const { return id; }

void Person::setName(const string& n) { name = InputChecker::cleanTrim(n); }
void Person::setSurname(const string& s) { surname = InputChecker::cleanTrim(s); }
void Person::setPatronymic(const string& p) { patronymic = InputChecker::cleanTrim(p); }
void Person::setAddress(const string& a) { address = InputChecker::cleanTrim(a); }
void Person::setEmail(const string& e) { email = InputChecker::cleanTrim(e); }
void Person::setBirthDate(int d, int m, int y) { birthDay = d; birthMonth = m; birthYear = y; }

void Person::addPhone(const string& raw, const string& type) {
    phones.emplace_back(raw, type);
}

string Person::getName() const { return name; }
string Person::getSurname() const { return surname; }
string Person::getPatronymic() const { return patronymic; }
string Person::getAddress() const { return address; }
string Person::getEmail() const { return email; }

string Person::getBirthDate() const {
    ostringstream oss;
    oss << birthDay << "." << birthMonth << "." << birthYear;
    return oss.str();
}

vector<TelephoneEntry> Person::getPhones() const { return phones; }

bool Person::validate() const {
    if (!InputChecker::checkName(name)) return false;
    if (!InputChecker::checkName(surname)) return false;
    if (!patronymic.empty() && !InputChecker::checkName(patronymic)) return false;
    if (!InputChecker::checkEmail(email)) return false;
    for (const auto& p : phones)
        if (!p.isValid()) return false;
    if (birthDay != 0 || birthMonth != 0 || birthYear != 0)
        if (!InputChecker::checkDate(birthDay, birthMonth, birthYear)) return false;
    return true;
}

bool Person::hasRequiredFields() const {
    return !name.empty() && !surname.empty() && !email.empty() && !phones.empty();
}