#pragma once
#include <string>
#include <vector>
#include "TelephoneEntry.h"
using namespace std;

class Person {
public:
    Person();
    explicit Person(int id);
    static int nextId();

    void setId(int id);
    int getId() const;

    void setName(const string& n);
    void setSurname(const string& s);
    void setPatronymic(const string& p);
    void setAddress(const string& a);
    void setEmail(const string& e);
    void setBirthDate(int d, int m, int y);
    void addPhone(const string& raw, const string& type = "home");

    string getName() const;
    string getSurname() const;
    string getPatronymic() const;
    string getAddress() const;
    string getEmail() const;
    string getBirthDate() const;
    vector<TelephoneEntry> getPhones() const;

    bool validate() const;
    bool hasRequiredFields() const;

private:
    int id;
    string name, surname, patronymic, address, email;
    int birthDay, birthMonth, birthYear;
    vector<TelephoneEntry> phones;
};