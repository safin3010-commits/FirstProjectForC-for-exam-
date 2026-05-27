#include "../header_files/database.h"
#include <iostream>

int main() {
  Database db;
  int choice;

  db.loadFromFile("../files_csv/groups.csv");

  while (true) {
    std::cout << "\n===========================\n";
    std::cout << "  БАЗА ДАННЫХ ГРУПП\n";
    std::cout << "===========================\n";
    std::cout << "1. Показать все группы\n";
    std::cout << "2. Добавить группу\n";
    std::cout << "3. Удалить группу\n";
    std::cout << "4. Сохранить базу\n";
    std::cout << "5. Сортировка по названию\n";
    std::cout << "6. Поиск по названию\n";
    std::cout << "7. Выборка по годам\n";
    std::cout << "8. Группы по факультету\n";
    std::cout << "9. Разделить по типу обучения\n";
    std::cout << "10. Загрузить БД из файла\n";
    std::cout << "0. Выход\n";
    std::cout << "===========================\n";
    std::cout << "Выбор: ";
    std::cin >> choice;

    if (choice == 0)
      break;

    if (choice == 1) {
      db.showAll();
    } else if (choice == 2) {
      db.addGroup();
    } else if (choice == 3) {
      db.showAll();
      std::cout << "Введите номер группы для удаления: ";
      int index;
      std::cin >> index;
      db.deleteGroup(index);
    } else if (choice == 4) {
      db.saveToFile("../files_csv/groups.csv");
    } else if (choice == 5) {
      db.sortByName();
      db.showAll();
    } else if (choice == 6) {
      std::cout << "Введите название группы: ";
      std::string name;
      std::cin.ignore();
      std::getline(std::cin, name);
      db.searchByName(name);
    } else if (choice == 7) {
      std::string fromStr, toStr;
      int from, to;

      std::cin.ignore(10000, '\n');

      std::cout << "Год от: ";
      std::getline(std::cin, fromStr);
      while (true) {
        try {
          from = std::stoi(fromStr);
          break;
        } catch (...) {
          std::cout << "Должно быть числом! Введите снова: ";
          std::getline(std::cin, fromStr);
        }
      }

      std::cout << "Год до: ";
      std::getline(std::cin, toStr);
      while (true) {
        try {
          to = std::stoi(toStr);
          break;
        } catch (...) {
          std::cout << "Должно быть числом! Введите снова: ";
          std::getline(std::cin, toStr);
        }
      }

      db.filterByYear(from, to);
    } else if (choice == 8) {
      std::cout << "Введите название факультета: ";
      std::string faculty;
      std::cin.ignore();
      std::getline(std::cin, faculty);
      db.showByFaculty(faculty);
    } else if (choice == 9) {
      db.splitByType();
      std::cout << "Программа завершается..." << std::endl;
      break;
    } else if (choice == 10) {
      db.loadFromFile("../files_csv/groups.csv");
    } else {
      std::cout << "Неверный пункт меню!" << std::endl;
    }
  }

  return 0;
}