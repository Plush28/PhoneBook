#pragma once
#include <QMainWindow>
#include <QTableWidget>
#include <QLineEdit>
#include <QComboBox>
#include <memory>
#include "../core/PhoneBookManager.h"

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(std::shared_ptr<PhoneBookManager> manager, QWidget* parent = nullptr);

private slots:
    void refreshTable();
    void onSearch();
    void onSortChanged(int index);
    void onAdd();
    void onEdit();
    void onDelete();

private:
    std::shared_ptr<PhoneBookManager> manager;
    QTableWidget* table;
    QLineEdit* searchEdit;
    QComboBox* sortCombo;

    void fillTable(const std::vector<Person>& people);
    int selectedContactId() const;
};