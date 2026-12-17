# Проектирование структуры (Задача 0)

## Структура проекта
- `src/core` — связующая логика (`PhoneBookManager`)
- `src/models` — классы предметной области (`Person`, `TelephoneEntry`)
- `src/storage` — работа с хранилищами (`IRepository`, `JsonFileRepository`, `SqlRepository`)
- `src/ui` — пользовательский интерфейс (`ConsoleMenu`, `MainWindow`)
- `src/validation` — проверка вводимых данных (`InputChecker`)

## Назначение классов
- `TelephoneEntry` — хранит один номер и его тип (рабочий, домашний, служебный), умеет приводить номер к единому формату.
- `Person` — один контакт: фамилия, имя, отчество, адрес, дата рождения, email, список номеров `TelephoneEntry`.
- `InputChecker` — статические методы проверки ФИО, телефона, email, даты рождения и типа телефона (регулярные выражения + очистка пробелов).
- `IRepository` — абстрактный интерфейс хранилища: `load()`, `save()`, `add()`, `remove()`, `update()`.
- `JsonFileRepository` — реализация `IRepository`, сохраняет контакты в файл `contacts.json`.
- `SqlRepository` — реализация `IRepository` через PostgreSQL (драйвер `QPSQL`).
- `PhoneBookManager` — управляет списком контактов, поиском, сортировкой; общается только с `IRepository`, не зная, файл это или база.
- `ConsoleMenu` — текстовое меню (Задача 1).
- `MainWindow` — окно Qt с таблицей `QTableWidget`, кнопками и диалогом `ContactDialog` (Задача 2).

## Выбор хранилища
В `config.txt` задаётся `storage=file` или `storage=db`, а также `gui=1` (окно Qt) или `gui=0` (консоль). `main.cpp` читает настройки и создаёт нужную реализацию `IRepository`.