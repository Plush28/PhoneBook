#pragma once
#include <vector>
#include "../models/Person.h"

class IRepository {
public:
    virtual ~IRepository() = default;
    virtual bool save(const std::vector<Person>& people) = 0;
    virtual std::vector<Person> load() = 0;
    virtual bool add(const Person& p) = 0;
    virtual bool remove(int id) = 0;
    virtual bool update(const Person& p) = 0;
};