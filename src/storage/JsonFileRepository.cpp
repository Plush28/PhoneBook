#include "JsonFileRepository.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <iostream>
#include <algorithm>


using json = nlohmann::json;

JsonFileRepository::JsonFileRepository(const std::string& path) : filePath(path) {}

bool JsonFileRepository::save(const std::vector<Person>& people) {
    json j;
    for (const auto& p : people) {
        json personJson;
        personJson["id"] = p.getId();
        personJson["name"] = p.getName();
        personJson["surname"] = p.getSurname();
        personJson["patronymic"] = p.getPatronymic();
        personJson["address"] = p.getAddress();
        personJson["email"] = p.getEmail();
        personJson["birthdate"] = p.getBirthDate();

        json phonesJson = json::array();
        for (const auto& ph : p.getPhones()) {
            phonesJson.push_back({
                {"number", ph.getFormatted()},
                {"type", ph.getType()}
            });
        }
        personJson["phones"] = phonesJson;
        j.push_back(personJson);
    }

    std::ofstream out(filePath);
    if (!out.is_open()) return false;
    out << j.dump(4);
    return true;
}

std::vector<Person> JsonFileRepository::load() {
    std::vector<Person> people;
    std::ifstream in(filePath);
    if (!in.is_open()) return people;

    try {
        json j;
        in >> j;
        for (const auto& item : j) {
            Person p(item.value("id", 0));
            p.setName(item.value("name", ""));
            p.setSurname(item.value("surname", ""));
            p.setPatronymic(item.value("patronymic", ""));
            p.setAddress(item.value("address", ""));
            p.setEmail(item.value("email", ""));

            std::string bdate = item.value("birthdate", "");
            if (!bdate.empty() && bdate != "0.0.0") {
                size_t p1 = bdate.find('.');
                size_t p2 = (p1 != std::string::npos) ? bdate.find('.', p1 + 1) : std::string::npos;
                if (p1 != std::string::npos && p2 != std::string::npos) {
                    int d = std::stoi(bdate.substr(0, p1));
                    int m = std::stoi(bdate.substr(p1 + 1, p2 - p1 - 1));
                    int y = std::stoi(bdate.substr(p2 + 1));
                    p.setBirthDate(d, m, y);
                }
            }

            if (item.contains("phones") && item["phones"].is_array()) {
                for (const auto& ph : item["phones"]) {
                    if (ph.is_object()) {
                        p.addPhone(ph.value("number", ""), ph.value("type", "home"));
                    } else if (ph.is_string()) {
                        p.addPhone(ph.get<std::string>(), "home");
                    }
                }
            }
            people.push_back(p);
        }
    } catch (const std::exception& e) {
        std::cerr << "Ошибка загрузки JSON: " << e.what() << std::endl;
    }
    return people;
}

bool JsonFileRepository::add(const Person& p) {
    auto people = load();
    people.push_back(p);
    return save(people);
}

bool JsonFileRepository::remove(int id) {
    auto people = load();
    auto it = std::remove_if(people.begin(), people.end(),
        [id](const Person& p) { return p.getId() == id; });
    if (it != people.end()) {
        people.erase(it, people.end());
        return save(people);
    }
    return false;
}

bool JsonFileRepository::update(const Person& p) {
    auto people = load();
    for (auto& item : people) {
        if (item.getId() == p.getId()) {
            item = p;
            return save(people);
        }
    }
    return false;
}