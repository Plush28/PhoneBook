#include <iostream>
#include <fstream>
#include <memory>
#include <string>
#include <QApplication>
#include "storage/JsonFileRepository.h"
#include "storage/SqlRepository.h"
#include "core/PhoneBookManager.h"
#include "ui/ConsoleMenu.h"
#include "ui/MainWindow.h"

int main(int argc, char* argv[]) {
    std::string storageType = "file";
    bool useGui = false;
    std::ifstream cfg("config.txt");
    std::string line;
    while (std::getline(cfg, line)) {
        if (line.rfind("storage=", 0) == 0) storageType = line.substr(8);
        if (line.rfind("gui=", 0) == 0) useGui = (line.substr(4) == "1");
    }

    if (useGui) {
        QApplication app(argc, argv);
        std::shared_ptr<IRepository> repo;
        if (storageType == "db") {
            repo = std::make_shared<SqlRepository>(
                "localhost", "phonebook", "postgres", "plusha28", 5432);
        } else {
            repo = std::make_shared<JsonFileRepository>("contacts.json");
        }
        auto manager = std::make_shared<PhoneBookManager>(repo);
        MainWindow w(manager);
        w.show();
        return app.exec();
    } else {
        QCoreApplication app(argc, argv);
        std::shared_ptr<IRepository> repo;
        if (storageType == "db") {
            repo = std::make_shared<SqlRepository>(
                "localhost", "phonebook", "postgres", "plusha28", 5432);
        } else {
            repo = std::make_shared<JsonFileRepository>("contacts.json");
        }
        auto manager = std::make_shared<PhoneBookManager>(repo);
        ConsoleMenu menu(manager);
        menu.run();
        return 0;
    }
}