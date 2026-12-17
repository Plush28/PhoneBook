#pragma once
#include "IRepository.h"
#include <QSqlDatabase>

class SqlRepository : public IRepository {
public:
    SqlRepository(const QString& host, const QString& dbName,
                  const QString& user, const QString& password, int port = 5432);
    ~SqlRepository() override;

    bool save(const std::vector<Person>& people) override;
    std::vector<Person> load() override;
    bool add(const Person& p) override;
    bool remove(int id) override;
    bool update(const Person& p) override;

private:
    QSqlDatabase db;
    bool ensureTables();
};