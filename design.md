# Проектирование структуры (Задача 0)

## Структура проекта
- `src/core` — связующая логика (`PhoneBookManager`)
- `src/models` — классы предметной области (`Person`, `TelephoneEntry`)
- `src/storage` — работа с хранилищами (`IRepository`, `JsonRepository`, `SqlRepository`)
- `src/ui` — пользовательский интерфейс (`ConsoleMenu`, `MainWindow`)
- `src/validation` — проверка вводимых данных (`DataValidator`)

## Назначение классов
- `TelephoneEntry` — хранит один номер и его тип (рабочий, домашний, служебный), умеет приводить номер к единому формату.
- `Person` — один контакт: фамилия, имя, отчество, адрес, дата рождения, email, список номеров `TelephoneEntry`.
- `InputChecker` — статические методы проверки ФИО, телефона, email и даты рождения через регулярные выражения.
- `IRepository` — абстрактный интерфейс хранилища: `load()`, `save()`, `remove()`, `update()`, `add()`.
- `JsonFileRepository` — реализация `IRepository`, сохраняет контакты в файл `contacts.json`.
- `SqlRepository` — реализация `IRepository` через PostgreSQL (драйвер `QPSQL`).
- `PhoneBookManager` — управляет списком контактов, поиском, сортировкой; общается только с `IRepository`, не зная, файл это или база.
- `ConsoleMenu` — текстовое меню.
- `MainWindow` — окно Qt.

