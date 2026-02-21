#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QFileDialog>
#include <QMessageBox>
#include <QTextStream>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), ui(new Ui::MainWindow) {
    ui->setupUi(this);

    connect(ui->addButton, &QPushButton::clicked, this, &MainWindow::onAddButtonClicked);
    connect(ui->updateButton, &QPushButton::clicked, this, &MainWindow::onUpdateButtonClicked);
    connect(ui->deleteButton, &QPushButton::clicked, this, &MainWindow::onDeleteButtonClicked);
    connect(ui->loadCSVButton, &QPushButton::clicked, this, &MainWindow::onLoadCSVButtonClicked);
    connect(ui->saveCSVButton, &QPushButton::clicked, this, &MainWindow::onSaveCSVButtonClicked);

    ui->tableWidget->setColumnCount(5);
    QStringList headers = {"Name", "Gender", "Country", "Disciplines", "Events"};
    ui->tableWidget->setHorizontalHeaderLabels(headers);
}

MainWindow::~MainWindow() {
    delete ui;
}

void MainWindow::displayAthletes() {
    ui->tableWidget->setRowCount(0);
    Athlete* current = athletes.getHead();

    while (current) {
        int row = ui->tableWidget->rowCount();
        ui->tableWidget->insertRow(row);

        ui->tableWidget->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(current->name)));
        ui->tableWidget->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(current->gender)));
        ui->tableWidget->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(current->country)));
        ui->tableWidget->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(current->disciplines)));
        ui->tableWidget->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(current->events)));

        current = current->next;
    }
}

void MainWindow::onAddButtonClicked() {
    QString name = ui->nameEdit->text();
    QString gender = ui->genderEdit->text();
    QString country = ui->countryEdit->text();
    QString disciplines = ui->disciplinesEdit->text();
    QString events = ui->eventsEdit->text();

    if (name.isEmpty() || gender.isEmpty() || country.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please fill in all required fields.");
        return;
    }

    Athlete newAthlete(name.toStdString(), gender.toStdString(), country.toStdString(),
                       disciplines.toStdString(), events.toStdString());
    athletes.addAthlete(newAthlete);

    displayAthletes();
    ui->nameEdit->clear();
    ui->genderEdit->clear();
    ui->countryEdit->clear();
    ui->disciplinesEdit->clear();
    ui->eventsEdit->clear();
}

void MainWindow::onUpdateButtonClicked() {
    QString name = ui->nameEdit->text();
    QString gender = ui->genderEdit->text();
    QString country = ui->countryEdit->text();
    QString disciplines = ui->disciplinesEdit->text();
    QString events = ui->eventsEdit->text();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter the name of the athlete to update.");
        return;
    }

    Athlete* athlete = athletes.findAthlete(name.toStdString());
    if (!athlete) {
        QMessageBox::warning(this, "Error", "Athlete not found.");
        return;
    }

    athlete->gender = gender.toStdString();
    athlete->country = country.toStdString();
    athlete->disciplines = disciplines.toStdString();
    athlete->events = events.toStdString();

    displayAthletes();
}

void MainWindow::onDeleteButtonClicked() {
    QString name = ui->nameEdit->text();

    if (name.isEmpty()) {
        QMessageBox::warning(this, "Input Error", "Please enter the name of the athlete to delete.");
        return;
    }

    athletes.deleteAthlete(name.toStdString());
    displayAthletes();
}

void MainWindow::onLoadCSVButtonClicked() {
    QString fileName = QFileDialog::getOpenFileName(this, "Open CSV File", "", "CSV Files (*.csv)");

    if (fileName.isEmpty()) {
        return;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot open file.");
        return;
    }

    QTextStream in(&file);
    athletes.clear();

    bool isHeader = true;
    while (!in.atEnd()) {
        QString line = in.readLine();
        if (isHeader) {
            isHeader = false;
            continue;
        }

        QStringList data = line.split(",");
        if (data.size() < 5) continue;

        Athlete newAthlete(data[0].trimmed().toStdString(),
                           data[1].trimmed().toStdString(),
                           data[2].trimmed().toStdString(),
                           data[3].trimmed().toStdString(),
                           data[4].trimmed().toStdString());

        athletes.addAthlete(newAthlete);
    }

    file.close();
    displayAthletes();
}

void MainWindow::onSaveCSVButtonClicked() {
    QString fileName = QFileDialog::getSaveFileName(this, "Save CSV File", "", "CSV Files (*.csv)");

    if (fileName.isEmpty()) {
        return;
    }

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Error", "Cannot save file.");
        return;
    }

    QTextStream out(&file);
    out << "Name,Gender,Country,Disciplines,Events\n";

    Athlete* current = athletes.getHead();
    while (current) {
        out << QString::fromStdString(current->name) << ","
            << QString::fromStdString(current->gender) << ","
            << QString::fromStdString(current->country) << ","
            << QString::fromStdString(current->disciplines) << ","
            << QString::fromStdString(current->events) << "\n";
        current = current->next;
    }

    file.close();
    QMessageBox::information(this, "Success", "Data saved successfully.");
}
