#pragma once
#include "IRepository.h"
#include <string>

class JsonFileRepository : public IRepository {
public:
    explicit JsonFileRepository(const std::string& path);
    bool save(const std::vector<Person>& people) override;
    std::vector<Person> load() override;
    bool add(const Person& p) override;
    bool remove(int id) override;
    bool update(const Person& p) override;

private:
    std::string filePath;
};