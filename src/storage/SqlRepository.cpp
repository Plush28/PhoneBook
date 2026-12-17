#include "SqlRepository.h"
#include <QSqlQuery>
#include <QSqlError>
#include <QVariant>
#include <QDebug>

SqlRepository::SqlRepository(const QString& host, const QString& dbName,
                             const QString& user, const QString& password, int port) {
    db = QSqlDatabase::addDatabase("QPSQL");
    db.setHostName(host);
    db.setDatabaseName(dbName);
    db.setUserName(user);
    db.setPassword(password);
    db.setPort(port);

    if (!db.open()) {
        qDebug() << "Ошибка подключения к PostgreSQL:" << db.lastError().text();
    } else {
        ensureTables();
    }
}

SqlRepository::~SqlRepository() {
    if (db.isOpen()) db.close();
}

bool SqlRepository::ensureTables() {
    QSqlQuery q(db);
    q.exec("CREATE TABLE IF NOT EXISTS contacts ("
           "id SERIAL PRIMARY KEY, "
           "name TEXT NOT NULL, "
           "surname TEXT NOT NULL, "
           "patronymic TEXT DEFAULT '', "
           "address TEXT DEFAULT '', "
           "email TEXT NOT NULL, "
           "birthdate TEXT DEFAULT '0.0.0')");
    q.exec("CREATE TABLE IF NOT EXISTS phones ("
           "id SERIAL PRIMARY KEY, "
           "contact_id INTEGER REFERENCES contacts(id) ON DELETE CASCADE, "
           "number TEXT NOT NULL, "
           "type TEXT NOT NULL)");
    return true;
}

bool SqlRepository::save(const std::vector<Person>& people) {
    // Простое сохранение: очищаем таблицы и вставляем заново
    QSqlQuery q(db);
    q.exec("DELETE FROM phones");
    q.exec("DELETE FROM contacts");

    for (const auto& p : people) {
        q.prepare("INSERT INTO contacts (id, name, surname, patronymic, address, email, birthdate) "
                  "VALUES (:id, :name, :surname, :patronymic, :address, :email, :birthdate)");
        q.bindValue(":id", p.getId());
        q.bindValue(":name", QString::fromStdString(p.getName()));
        q.bindValue(":surname", QString::fromStdString(p.getSurname()));
        q.bindValue(":patronymic", QString::fromStdString(p.getPatronymic()));
        q.bindValue(":address", QString::fromStdString(p.getAddress()));
        q.bindValue(":email", QString::fromStdString(p.getEmail()));
        q.bindValue(":birthdate", QString::fromStdString(p.getBirthDate()));
        if (!q.exec()) {
            qDebug() << "Ошибка INSERT contact:" << q.lastError().text();
            return false;
        }

        for (const auto& ph : p.getPhones()) {
            QSqlQuery pq(db);
            pq.prepare("INSERT INTO phones (contact_id, number, type) VALUES (:cid, :number, :type)");
            pq.bindValue(":cid", p.getId());
            pq.bindValue(":number", QString::fromStdString(ph.getFormatted()));
            pq.bindValue(":type", QString::fromStdString(ph.getType()));
            pq.exec();
        }
    }
    return true;
}

std::vector<Person> SqlRepository::load() {
    std::vector<Person> people;
    QSqlQuery q(db);
    q.exec("SELECT id, name, surname, patronymic, address, email, birthdate FROM contacts ORDER BY id");

    while (q.next()) {
        Person p(q.value(0).toInt());
        p.setName(q.value(1).toString().toStdString());
        p.setSurname(q.value(2).toString().toStdString());
        p.setPatronymic(q.value(3).toString().toStdString());
        p.setAddress(q.value(4).toString().toStdString());
        p.setEmail(q.value(5).toString().toStdString());

        QString bd = q.value(6).toString();
        if (!bd.isEmpty() && bd != "0.0.0") {
            QStringList parts = bd.split('.');
            if (parts.size() == 3) {
                p.setBirthDate(parts[0].toInt(), parts[1].toInt(), parts[2].toInt());
            }
        }

        QSqlQuery pq(db);
        pq.prepare("SELECT number, type FROM phones WHERE contact_id = :cid");
        pq.bindValue(":cid", p.getId());
        pq.exec();
        while (pq.next()) {
            p.addPhone(pq.value(0).toString().toStdString(),
                       pq.value(1).toString().toStdString());
        }

        people.push_back(p);
    }
    return people;
}

bool SqlRepository::add(const Person& p) {
    auto people = load();
    people.push_back(p);
    return save(people);
}

bool SqlRepository::remove(int id) {
    QSqlQuery q(db);
    q.prepare("DELETE FROM contacts WHERE id = :id");
    q.bindValue(":id", id);
    return q.exec();
}

bool SqlRepository::update(const Person& p) {
    auto people = load();
    for (auto& item : people) {
        if (item.getId() == p.getId()) {
            item = p;
            return save(people);
        }
    }
    return false;
}