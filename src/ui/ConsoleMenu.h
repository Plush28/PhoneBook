#pragma once
#include <memory>
#include <functional>
#include "../core/PhoneBookManager.h"
using namespace std;

class ConsoleMenu {
public:
    explicit ConsoleMenu(shared_ptr<PhoneBookManager> manager);
    void run();

private:
    shared_ptr<PhoneBookManager> manager;
    string prompt(const string& text);
    string promptValidated(const string& text,
                                function<bool(const string&)> validator,
                                bool allowEmpty);
    void printPerson(const Person& p) const;
};