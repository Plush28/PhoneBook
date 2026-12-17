#include "ConsoleMenu.h"
#include "../validation/InputChecker.h"
#include <iostream>
using namespace std;

ConsoleMenu::ConsoleMenu(shared_ptr<PhoneBookManager> manager)
    : manager(manager) {}

string ConsoleMenu::prompt(const string& text) {
    cout << text;
    string input;
    getline(cin, input);
    return input;
}

string ConsoleMenu::promptValidated(const string& text, function<bool(const string&)> validator, bool allowEmpty) {
    while (true) {
        string value = prompt(text);
        if (allowEmpty && value.empty()) return value;
        if (validator(value)) return value;
        cout << "  Неверный формат. Попробуйте снова.\n";
    }
}

void ConsoleMenu::printPerson(const Person& p) const {
    cout << "ID: " << p.getId() << "\n";
    cout << "Имя: " << p.getName() << "\n";
    cout << "Фамилия: " << p.getSurname() << "\n";
    cout << "Отчество: " << p.getPatronymic() << "\n";
    cout << "Email: " << p.getEmail() << "\n";
    cout << "Адрес: " << p.getAddress() << "\n";
    cout << "Дата рождения: " << p.getBirthDate() << "\n";
    cout << "Телефоны:\n";
    for (const auto& ph : p.getPhones()) {
        cout << "  - " << ph.getFormatted() << " (" << ph.getType() << ")\n";
    }
    cout << "\n";
}

void ConsoleMenu::run() {
    while (true) {
        cout << "Меню:\n";
        cout << "1. Показать все контакты\n";
        cout << "2. Добавить контакт\n";
        cout << "3. Редактировать контакт\n";
        cout << "4. Удалить контакт\n";
        cout << "5. Поиск\n";
        cout << "6. Сортировка\n";
        cout << "7. Выход\n";
        cout << "Выбор: ";

        string choiceStr;
        getline(cin, choiceStr);
        int choice = 0;
        try { choice = stoi(choiceStr); }
        catch (...) { cout << "Неверный ввод.\n\n"; continue; }

        switch (choice) {
            case 1: {
                auto list = manager->getAllContacts();
                if (list.empty()) cout << "Список пуст\n\n";
                else for (const auto& p : list) printPerson(p);
                break;
            }
            case 2: {
                Person p;
                p.setName(promptValidated("Имя: ", InputChecker::checkName, false));
                p.setSurname(promptValidated("Фамилия: ", InputChecker::checkName, false));
                p.setEmail(promptValidated("E-mail: ", InputChecker::checkEmail, false));
                p.addPhone(
    promptValidated("Телефон: ", InputChecker::checkPhone, false),
    promptValidated("Тип (рабочий/домашний/служебный): ", InputChecker::checkPhoneType, false)
);
                p.setPatronymic(promptValidated("Отчество (необязательно): ", InputChecker::checkName, true));
                p.setAddress(prompt("Адрес (необязательно): "));

                string bd = promptValidated("Дата рождения дд.мм.гггг (необязательно): ",
                    [](const string& s) -> bool {
                        if (s.empty()) return true;
                        size_t p1 = s.find('.'), p2 = s.find('.', p1 + 1);
                        if (p1 == string::npos || p2 == string::npos) return false;
                        try {
                            int d = stoi(s.substr(0, p1));
                            int m = stoi(s.substr(p1 + 1, p2 - p1 - 1));
                            int y = stoi(s.substr(p2 + 1));
                            return InputChecker::checkDate(d, m, y);
                        } catch (...) { return false; }
                    }, true);

                if (!bd.empty()) {
                    size_t p1 = bd.find('.'), p2 = bd.find('.', p1 + 1);
                    int d = stoi(bd.substr(0, p1));
                    int m = stoi(bd.substr(p1 + 1, p2 - p1 - 1));
                    int y = stoi(bd.substr(p2 + 1));
                    p.setBirthDate(d, m, y);
                }

                if (manager->addContact(p)) cout << "Контакт добавлен.\n\n";
                else cout << "Ошибка валидации.\n\n";
                break;
            }
            case 3: {
                int id = 0;
                try { id = stoi(prompt("ID контакта: ")); }
                catch (...) { cout << "Неверный ID.\n\n"; continue; }
                auto opt = manager->getContactById(id);
                if (!opt) { cout << "Не найден.\n\n"; continue; }
                Person p = *opt;
                cout << "Пустое поле — не менять.\n";

                string n = prompt("Новое имя [" + p.getName() + "]: ");
                if (!n.empty()) {
                    if (!InputChecker::checkName(n)) cout << "Неверное имя.\n";
                    else p.setName(n);
                }
                string s = prompt("Новая фамилия [" + p.getSurname() + "]: ");
                if (!s.empty()) {
                    if (!InputChecker::checkName(s)) cout << "Неверная фамилия.\n";
                    else p.setSurname(s);
                }
                string e = prompt("Новый email [" + p.getEmail() + "]: ");
                if (!e.empty()) {
                    if (!InputChecker::checkEmail(e)) cout << "Неверный email.\n";
                    else p.setEmail(e);
                }
                string ph = prompt("Новый телефон (добавится, пусто — пропустить): ");
                if (!ph.empty()) {
                    if (!InputChecker::checkPhone(ph)) cout << "Неверный телефон.\n";
                    else p.addPhone(ph, promptValidated("Тип (рабочий/домашний/служебный): ", InputChecker::checkPhoneType, false));
                }

                if (manager->updateContact(p)) cout << "Обновлено.\n\n";
                else cout << "Ошибка валидации.\n\n";
                break;
            }
            case 4: {
                int id = 0;
                try { id = stoi(prompt("ID для удаления: ")); }
                catch (...) { cout << "Неверный ID.\n\n"; continue; }
                if (manager->removeContact(id)) cout << "Удалено.\n\n";
                else cout << "Не найден.\n\n";
                break;
            }
            case 5: {
                string q = prompt("Запрос (ищет по всем полям): ");
                auto res = manager->searchByAllFields(q);
                if (res.empty()) cout << "Ничего не найдено.\n\n";
                else for (const auto& p : res) printPerson(p);
                break;
            }
            case 6: {
                string type = prompt("1. Фамилия 2. Имя 3. Отчество 4. Email 5. Адрес 6. Дата рождения 7. Телефон: ");
                if (type == "1") manager->sortBySurname();
                else if (type == "2") manager->sortByName();
                else if (type == "3") manager->sortByPatronymic();
                else if (type == "4") manager->sortByEmail();
                else if (type == "5") manager->sortByAddress();
                else if (type == "6") manager->sortByBirthDate();
                else if (type == "7") manager->sortByPhone();
                else cout << "Неверный выбор.\n\n";
                cout << "Отсортировано. Пункт 1 для просмотра.\n\n";
                break;
            }
            case 7:
                cout << "Выход...\n";
                return;
            default:
                cout << "Неверный выбор.\n\n";
        }
    }
}