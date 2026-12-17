#include "MainWindow.h"
#include "../validation/InputChecker.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QDialog>
#include <QFormLayout>
#include <QDialogButtonBox>
#include <QDateEdit>
#include <QDate>

class ContactDialog : public QDialog {
public:
    ContactDialog(QWidget* parent = nullptr) : QDialog(parent) {
        setWindowTitle("Контакт");
        auto* form = new QFormLayout(this);

        nameEdit = new QLineEdit(this);
        surnameEdit = new QLineEdit(this);
        patronymicEdit = new QLineEdit(this);
        addressEdit = new QLineEdit(this);
        emailEdit = new QLineEdit(this);
        phoneEdit = new QLineEdit(this);
        typeCombo = new QComboBox(this);
        typeCombo->addItems({"рабочий", "домашний", "служебный"});
        dateEdit = new QDateEdit(this);
        dateEdit->setCalendarPopup(true);
        dateEdit->setDate(QDate(2000, 1, 1));
        dateEdit->setDisplayFormat("dd.MM.yyyy");

        form->addRow("Имя*:", nameEdit);
        form->addRow("Фамилия*:", surnameEdit);
        form->addRow("Отчество:", patronymicEdit);
        form->addRow("Адрес:", addressEdit);
        form->addRow("Email*:", emailEdit);
        form->addRow("Телефон*:", phoneEdit);
        form->addRow("Тип:", typeCombo);
        form->addRow("Дата рождения:", dateEdit);

        auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
        form->addRow(buttons);
        connect(buttons, &QDialogButtonBox::accepted, this, &QDialog::accept);
        connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
    }

    Person getPerson(int id = 0) {
        Person p(id);
        p.setName(nameEdit->text().toStdString());
        p.setSurname(surnameEdit->text().toStdString());
        p.setPatronymic(patronymicEdit->text().toStdString());
        p.setAddress(addressEdit->text().toStdString());
        p.setEmail(emailEdit->text().toStdString());
        p.addPhone(phoneEdit->text().toStdString(), typeCombo->currentText().toStdString());
        QDate d = dateEdit->date();
        p.setBirthDate(d.day(), d.month(), d.year());
        return p;
    }

    void setPerson(const Person& p) {
        nameEdit->setText(QString::fromStdString(p.getName()));
        surnameEdit->setText(QString::fromStdString(p.getSurname()));
        patronymicEdit->setText(QString::fromStdString(p.getPatronymic()));
        addressEdit->setText(QString::fromStdString(p.getAddress()));
        emailEdit->setText(QString::fromStdString(p.getEmail()));
        if (!p.getPhones().empty()) {
            phoneEdit->setText(QString::fromStdString(p.getPhones()[0].getFormatted()));
            typeCombo->setCurrentText(QString::fromStdString(p.getPhones()[0].getType()));
        }
    }

private:
    QLineEdit *nameEdit, *surnameEdit, *patronymicEdit, *addressEdit, *emailEdit, *phoneEdit;
    QComboBox* typeCombo;
    QDateEdit* dateEdit;
};

MainWindow::MainWindow(std::shared_ptr<PhoneBookManager> manager, QWidget* parent)
    : QMainWindow(parent), manager(manager) {
    setWindowTitle("Телефонный справочник");
    resize(900, 600);

    auto* central = new QWidget(this);
    auto* layout = new QVBoxLayout(central);

    auto* topLayout = new QHBoxLayout();
    searchEdit = new QLineEdit(this);
    searchEdit->setPlaceholderText("Поиск по всем полям...");
    auto* searchBtn = new QPushButton("Найти", this);
    sortCombo = new QComboBox(this);
    sortCombo->addItems({"Без сортировки", "По фамилии", "По имени", "По email", "По дате", "По телефону"});
    topLayout->addWidget(new QLabel("Поиск:", this));
    topLayout->addWidget(searchEdit);
    topLayout->addWidget(searchBtn);
    topLayout->addWidget(new QLabel("Сортировка:", this));
    topLayout->addWidget(sortCombo);
    layout->addLayout(topLayout);

    table = new QTableWidget(this);
    table->setColumnCount(7);
    table->setHorizontalHeaderLabels({"ID", "Имя", "Фамилия", "Email", "Телефон", "Тип", "Дата рождения"});
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    layout->addWidget(table);

    auto* btnLayout = new QHBoxLayout();
    auto* addBtn = new QPushButton("Добавить", this);
    auto* editBtn = new QPushButton("Редактировать", this);
    auto* delBtn = new QPushButton("Удалить", this);
    btnLayout->addWidget(addBtn);
    btnLayout->addWidget(editBtn);
    btnLayout->addWidget(delBtn);
    layout->addLayout(btnLayout);

    setCentralWidget(central);

    connect(searchBtn, &QPushButton::clicked, this, &MainWindow::onSearch);
    connect(searchEdit, &QLineEdit::returnPressed, this, &MainWindow::onSearch);
    connect(sortCombo, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onSortChanged);
    connect(addBtn, &QPushButton::clicked, this, &MainWindow::onAdd);
    connect(editBtn, &QPushButton::clicked, this, &MainWindow::onEdit);
    connect(delBtn, &QPushButton::clicked, this, &MainWindow::onDelete);

    refreshTable();
}

void MainWindow::fillTable(const std::vector<Person>& people) {
    table->setRowCount(0);
    for (const auto& p : people) {
        int row = table->rowCount();
        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(QString::number(p.getId())));
        table->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(p.getName())));
        table->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(p.getSurname())));
        table->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(p.getEmail())));
        QString phone = p.getPhones().empty() ? "" : QString::fromStdString(p.getPhones()[0].getFormatted());
        QString type = p.getPhones().empty() ? "" : QString::fromStdString(p.getPhones()[0].getType());
        table->setItem(row, 4, new QTableWidgetItem(phone));
        table->setItem(row, 5, new QTableWidgetItem(type));
        table->setItem(row, 6, new QTableWidgetItem(QString::fromStdString(p.getBirthDate())));
    }
}

void MainWindow::refreshTable() {
    fillTable(manager->getAllContacts());
}

int MainWindow::selectedContactId() const {
    int row = table->currentRow();
    if (row < 0) return -1;
    auto* item = table->item(row, 0);
    return item ? item->text().toInt() : -1;
}

void MainWindow::onSearch() {
    std::string q = searchEdit->text().toStdString();
    if (q.empty()) { refreshTable(); return; }
    fillTable(manager->searchByAllFields(q));
}

void MainWindow::onSortChanged(int index) {
    switch (index) {
        case 1: manager->sortBySurname(); break;
        case 2: manager->sortByName(); break;
        case 3: manager->sortByEmail(); break;
        case 4: manager->sortByBirthDate(); break;
        case 5: manager->sortByPhone(); break;
        default: break;
    }
    refreshTable();
}

void MainWindow::onAdd() {
    ContactDialog dlg(this);
    if (dlg.exec() == QDialog::Accepted) {
        Person p = dlg.getPerson();
        if (!manager->addContact(p)) {
            QMessageBox::warning(this, "Ошибка", "Неверные данные контакта!");
        }
        refreshTable();
    }
}

void MainWindow::onEdit() {
    int id = selectedContactId();
    if (id < 0) { QMessageBox::information(this, "Внимание", "Выберите контакт."); return; }
    auto opt = manager->getContactById(id);
    if (!opt) return;

    ContactDialog dlg(this);
    dlg.setPerson(*opt);
    if (dlg.exec() == QDialog::Accepted) {
        Person p = dlg.getPerson(id);
        if (!manager->updateContact(p)) {
            QMessageBox::warning(this, "Ошибка", "Неверные данные!");
        }
        refreshTable();
    }
}

void MainWindow::onDelete() {
    int id = selectedContactId();
    if (id < 0) { QMessageBox::information(this, "Внимание", "Выберите контакт."); return; }
    if (QMessageBox::question(this, "Удалить?", "Точно удалить контакт?") == QMessageBox::Yes) {
        manager->removeContact(id);
        refreshTable();
    }
}