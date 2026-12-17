#include "PhoneBookManager.h"
#include <algorithm>
#include <cctype>
#include <tuple>
using namespace std;

PhoneBookManager::PhoneBookManager(shared_ptr<IRepository> repo)
    : repository(repo) {
    loadFromRepo();
}

bool PhoneBookManager::addContact(const Person& p) {
    if (!p.hasRequiredFields() || !p.validate()) return false;

    Person np = p;
    if (np.getId() == 0) {
        int maxId = 0;
        for (const auto& c : contacts)
            if (c.getId() > maxId) maxId = c.getId();
        np.setId(maxId + 1);
    }

    contacts.push_back(np);
    saveToRepo();
    return true;
}

bool PhoneBookManager::removeContact(int id) {
    auto it = remove_if(contacts.begin(), contacts.end(),
        [id](const Person& p) { return p.getId() == id; });
    if (it != contacts.end()) {
        contacts.erase(it, contacts.end());
        saveToRepo();
        return true;
    }
    return false;
}

bool PhoneBookManager::updateContact(const Person& p) {
    if (!p.validate()) return false;
    for (auto& existing : contacts) {
        if (existing.getId() == p.getId()) {
            existing = p;
            saveToRepo();
            return true;
        }
    }
    return false;
}

vector<Person> PhoneBookManager::getAllContacts() const { return contacts; }

optional<Person> PhoneBookManager::getContactById(int id) const {
    for (const auto& p : contacts)
        if (p.getId() == id) return p;
    return nullopt;
}

vector<Person> PhoneBookManager::searchByName(const string& query) const {
    vector<Person> result;
    string lower = query;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    for (const auto& p : contacts) {
        string n = p.getName(), s = p.getSurname();
        transform(n.begin(), n.end(), n.begin(), ::tolower);
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        if (n.find(lower) != string::npos || s.find(lower) != string::npos)
            result.push_back(p);
    }
    return result;
}

vector<Person> PhoneBookManager::searchByEmail(const string& query) const {
    vector<Person> result;
    string lower = query;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);
    for (const auto& p : contacts) {
        string e = p.getEmail();
        transform(e.begin(), e.end(), e.begin(), ::tolower);
        if (e.find(lower) != string::npos) result.push_back(p);
    }
    return result;
}

vector<Person> PhoneBookManager::searchByPhone(const string& query) const {
    vector<Person> result;
    for (const auto& p : contacts) {
        for (const auto& ph : p.getPhones()) {
            if (ph.getFormatted().find(query) != string::npos) {
                result.push_back(p);
                break;
            }
        }
    }
    return result;
}

void PhoneBookManager::sortBySurname() {
    sort(contacts.begin(), contacts.end(),
        [](const Person& a, const Person& b) {
            return a.getSurname() < b.getSurname();
        });
}

void PhoneBookManager::sortByEmail() {
    sort(contacts.begin(), contacts.end(),
        [](const Person& a, const Person& b) {
            return a.getEmail() < b.getEmail();
        });
}

void PhoneBookManager::sortByPhone() {
    sort(contacts.begin(), contacts.end(),
        [](const Person& a, const Person& b) {
            auto pa = a.getPhones(), pb = b.getPhones();
            if (pa.empty() && pb.empty()) return false;
            if (pa.empty()) return true;
            if (pb.empty()) return false;
            return pa[0].getFormatted() < pb[0].getFormatted();
        });
}

void PhoneBookManager::loadFromRepo() { contacts = repository->load(); }
void PhoneBookManager::saveToRepo() { repository->save(contacts); }

void PhoneBookManager::sortByName() {
    sort(contacts.begin(), contacts.end(),
        [](const Person& a, const Person& b) {
            return a.getName() < b.getName();
        });
}

void PhoneBookManager::sortByPatronymic() {
    sort(contacts.begin(), contacts.end(),
        [](const Person& a, const Person& b) {
            return a.getPatronymic() < b.getPatronymic();
        });
}

void PhoneBookManager::sortByAddress() {
    sort(contacts.begin(), contacts.end(),
        [](const Person& a, const Person& b) {
            return a.getAddress() < b.getAddress();
        });
}

void PhoneBookManager::sortByBirthDate() {
    sort(contacts.begin(), contacts.end(),
        [](const Person& a, const Person& b) {
            // Разбираем "dd.mm.yyyy"
            auto parse = [](const std::string& s) {
                size_t p1 = s.find('.');
                size_t p2 = (p1 != std::string::npos) ? s.find('.', p1 + 1) : std::string::npos;
                if (p1 == std::string::npos || p2 == std::string::npos) return std::make_tuple(0,0,0);
                int d = std::stoi(s.substr(0, p1));
                int m = std::stoi(s.substr(p1 + 1, p2 - p1 - 1));
                int y = std::stoi(s.substr(p2 + 1));
                return std::make_tuple(y, m, d);
            };
            return parse(a.getBirthDate()) < parse(b.getBirthDate());
        });
}

vector<Person> PhoneBookManager::searchByAllFields(const string& query) const {
    vector<Person> result;
    string lower = query;
    transform(lower.begin(), lower.end(), lower.begin(), ::tolower);

    for (const auto& p : contacts) {
        string n = p.getName(), s = p.getSurname(), pat = p.getPatronymic();
        string e = p.getEmail(), a = p.getAddress(), bd = p.getBirthDate();
        transform(n.begin(), n.end(), n.begin(), ::tolower);
        transform(s.begin(), s.end(), s.begin(), ::tolower);
        transform(pat.begin(), pat.end(), pat.begin(), ::tolower);
        transform(e.begin(), e.end(), e.begin(), ::tolower);
        transform(a.begin(), a.end(), a.begin(), ::tolower);

        bool found = (n.find(lower) != string::npos ||
                      s.find(lower) != string::npos ||
                      pat.find(lower) != string::npos ||
                      e.find(lower) != string::npos ||
                      a.find(lower) != string::npos ||
                      bd.find(lower) != string::npos);

        if (!found) {
            for (const auto& ph : p.getPhones()) {
                if (ph.getFormatted().find(query) != string::npos ||
                    ph.getType().find(lower) != string::npos) {
                    found = true;
                    break;
                }
            }
        }

        if (found) result.push_back(p);
    }
    return result;
}