#pragma once
#include <vector>
#include <string>
#include <memory>
#include <optional>
#include "../models/Person.h"
#include "../storage/IRepository.h"
using namespace std;

class PhoneBookManager {
public:
    explicit PhoneBookManager(shared_ptr<IRepository> repo);

    bool addContact(const Person& p);
    bool removeContact(int id);
    bool updateContact(const Person& p);

    vector<Person> getAllContacts() const;
    optional<Person> getContactById(int id) const;

    vector<Person> searchByName(const string& query) const;
    vector<Person> searchByEmail(const string& query) const;
    vector<Person> searchByPhone(const string& query) const;
    vector<Person> searchByAllFields(const string& query) const;

    void sortBySurname();
    void sortByEmail();
    void sortByPhone();
    void sortByName();
    void sortByPatronymic();
    void sortByAddress();
    void sortByBirthDate();

private:
    shared_ptr<IRepository> repository;
    vector<Person> contacts;
    void loadFromRepo();
    void saveToRepo();
};