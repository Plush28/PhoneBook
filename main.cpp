#include <iostream>
#include <memory>
#include "storage/JsonFileRepository.h"
#include "core/PhoneBookManager.h"
#include "ui/ConsoleMenu.h"

int main() {
    auto repo = std::make_shared<JsonFileRepository>("contacts.json");
    auto manager = std::make_shared<PhoneBookManager>(repo);
    ConsoleMenu menu(manager);
    menu.run();
    return 0;
}