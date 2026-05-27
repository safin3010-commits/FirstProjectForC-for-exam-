#include "../header_files/database.h"
#include <algorithm>
#include <fstream>
#include <iomanip>
#include <iostream>
#include <sstream>

Database::Database() {}
// Для построчного чтения файла
void Database::loadFromFile(std::string filename) {
  std::ifstream file(filename);
  if (!file.is_open()) {
    std::cout << "Файл не найден!" << std::endl;
    return;
  }

  groups.clear();

  std::string line;
  while (std::getline(file, line)) {
    if (line.empty())
      continue;

    std::stringstream ss(line);
    std::string token;
    Group g;

    std::getline(ss, token, ',');
    g.setGroupName(token);
    std::getline(ss, token, ',');
    g.setYear(std::stoi(token));
    std::getline(ss, token, ',');
    g.setTypeLearning(token[0]);
    std::getline(ss, token, ',');
    g.setFaculty(token);
    std::getline(ss, token, ',');
    g.setSuperman(token);
    std::getline(ss, token, ',');
    g.setCountPeople(std::stoi(token));

    groups.push_back(g);
  }
  file.close();
  std::cout << "База данных загружена!" << std::endl;
}
void Database::saveToFile(std::string filename) {
  std::ofstream file(filename);
  if (!file.is_open()) {
    std::cout << "Ошибка сохранения!" << std::endl;
    return;
  }

  for (int i = 0; i < groups.size(); i++) {
    file << groups[i].getGroupName() << "," << groups[i].getYear() << ","
         << groups[i].getTypeLearning() << "," << groups[i].getFaculty() << ","
         << groups[i].getSuperman() << "," << groups[i].getCountPeople()
         << "\n";
  }

  file.close();
  std::cout << "База данных сохранена!" << std::endl;
}

void Database::addGroup() {
  Group g;
  std::string name, faculty, superman, yearStr, countStr, typeStr;
  int year, count;
  char type;

  std::cin.ignore(10000, '\n');

  std::cout << "Название группы: ";
  std::getline(std::cin, name);
  while (name.empty()) {
    std::cout << "Не может быть пустым! Введите снова: ";
    std::getline(std::cin, name);
  }
  g.setGroupName(name);

  std::cout << "Год набора: ";
  std::getline(std::cin, yearStr);
  while (true) {
    try {
      year = std::stoi(yearStr);
      break;
    } catch (...) {
      std::cout << "Должно быть числом! Введите снова: ";
      std::getline(std::cin, yearStr);
    }
  }
  g.setYear(year);

  std::cout << "Тип (B-бакалавриат, S-специалитет, M-магистратура): ";
  std::getline(std::cin, typeStr);
  while (typeStr.empty() ||
         (typeStr[0] != 'B' && typeStr[0] != 'S' && typeStr[0] != 'M')) {
    std::cout << "Неверный тип! Введите B, S или M: ";
    std::getline(std::cin, typeStr);
  }
  type = typeStr[0];
  g.setTypeLearning(type);

  std::cout << "Факультет: ";
  std::getline(std::cin, faculty);
  while (faculty.empty()) {
    std::cout << "Не может быть пустым! Введите снова: ";
    std::getline(std::cin, faculty);
  }
  g.setFaculty(faculty);

  std::cout << "Староста: ";
  std::getline(std::cin, superman);
  while (superman.empty()) {
    std::cout << "Не может быть пустым! Введите снова: ";
    std::getline(std::cin, superman);
  }
  g.setSuperman(superman);

  std::cout << "Количество человек: ";
  std::getline(std::cin, countStr);
  while (true) {
    try {
      count = std::stoi(countStr);
      break;
    } catch (...) {
      std::cout << "Должно быть числом! Введите снова: ";
      std::getline(std::cin, countStr);
    }
  }
  g.setCountPeople(count);

  groups.push_back(g);
  std::cout << "Группа добавлена!" << std::endl;
}
int strLen(const std::string &s) {
  int len = 0;
  for (int i = 0; i < s.size();) {
    unsigned char c = s[i];
    if (c < 0x80) {
      i += 1;
    } else if (c < 0xE0) {
      i += 2;
    } else {
      i += 3;
    }
    len++;
  }
  return len;
}

std::string padStr(const std::string &s, int width) {
  int spaces = width - strLen(s);
  if (spaces < 0)
    spaces = 0;
  return s + std::string(spaces, ' ');
}
void Database::showAll() {
  if (groups.empty()) {
    std::cout << "База данных пуста!" << std::endl;
    return;
  }

  std::cout << "\n";
  std::cout << padStr("№", 4) << " | " << padStr("Название", 10) << " | "
            << padStr("Год", 4) << " | " << padStr("Тип", 3) << " | "
            << padStr("Факультет", 27) << " | " << padStr("Староста", 20)
            << " | "
            << "Кол-во\n";
  std::cout << std::string(100, '-') << "\n";

  for (int i = 0; i < groups.size(); i++) {
    std::cout << std::setw(4) << i + 1 << " | "
              << padStr(groups[i].getGroupName(), 10) << " | " << std::setw(4)
              << groups[i].getYear() << " | " << groups[i].getTypeLearning()
              << " | " << padStr(groups[i].getFaculty(), 30) << " | "
              << padStr(groups[i].getSuperman(), 20) << " | "
              << groups[i].getCountPeople() << "\n";
  }
  std::cout << std::string(100, '-') << "\n";
}

void Database::deleteGroup(int index) {
  if (groups.empty()) {
    std::cout << "База данных пуста!" << std::endl;
    return;
  }

  if (index < 1 || index > groups.size()) {
    std::cout << "Неверный номер!" << std::endl;
    return;
  }

  groups.erase(groups.begin() + index - 1);
  std::cout << "Группа удалена!" << std::endl;
}

void Database::sortByName() {
  if (groups.empty()) {
    std::cout << "База данных пуста!" << std::endl;
    return;
  }

  for (int i = 0; i < groups.size() - 1; i++) {
    for (int j = 0; j < groups.size() - i - 1; j++) {
      if (groups[j].getGroupName() > groups[j + 1].getGroupName()) {
        Group temp = groups[j];
        groups[j] = groups[j + 1];
        groups[j + 1] = temp;
      }
    }
  }

  std::cout << "База отсортирована!" << std::endl;
}

void Database::searchByName(std::string name) {
  if (groups.empty()) {
    std::cout << "База данных пуста!" << std::endl;
    return;
  }

  bool found = false;

  for (int i = 0; i < groups.size(); i++) {
    if (groups[i].getGroupName() == name) {
      std::cout << "\nНайдена группа:\n";
      std::cout << "Название: " << groups[i].getGroupName() << "\n";
      std::cout << "Год: " << groups[i].getYear() << "\n";
      std::cout << "Тип: " << groups[i].getTypeLearning() << "\n";
      std::cout << "Факультет: " << groups[i].getFaculty() << "\n";
      std::cout << "Староста: " << groups[i].getSuperman() << "\n";
      std::cout << "Кол-во: " << groups[i].getCountPeople() << "\n";
      found = true;
    }
  }

  if (!found) {
    std::cout << "Группа не найдена!" << std::endl;
  }
}

void Database::filterByYear(int from, int to) {
  if (groups.empty()) {
    std::cout << "База данных пуста!" << std::endl;
    return;
  }

  bool found = false;

  std::cout << "\nГруппы набранные с " << from << " по " << to << ":\n";
  std::cout << "-------------------------------------------\n";

  for (int i = 0; i < groups.size(); i++) {
    if (groups[i].getYear() >= from && groups[i].getYear() <= to) {
      std::cout << i + 1 << ". " << groups[i].getGroupName() << " | "
                << groups[i].getYear() << " | " << groups[i].getTypeLearning()
                << " | " << groups[i].getFaculty() << " | "
                << groups[i].getSuperman() << " | "
                << groups[i].getCountPeople() << "\n";
      found = true;
    }
  }

  if (!found) {
    std::cout << "Группы не найдены!" << std::endl;
  }
}

void Database::showByFaculty(std::string faculty) {
  if (groups.empty()) {
    std::cout << "База данных пуста!" << std::endl;
    return;
  }

  std::vector<Group> result;

  for (int i = 0; i < groups.size(); i++) {
    if (groups[i].getFaculty() == faculty) {
      result.push_back(groups[i]);
    }
  }

  if (result.empty()) {
    std::cout << "Группы не найдены!" << std::endl;
    return;
  }

  for (int i = 0; i < result.size() - 1; i++) {
    for (int j = 0; j < result.size() - i - 1; j++) {
      if (result[j].getCountPeople() > result[j + 1].getCountPeople()) {
        Group temp = result[j];
        result[j] = result[j + 1];
        result[j + 1] = temp;
      }
    }
  }

  std::cout << "\nГруппы факультета " << faculty << ":\n";
  std::cout << "-------------------------------------------\n";

  for (int i = 0; i < result.size(); i++) {
    std::cout << i + 1 << ". " << result[i].getGroupName() << " | "
              << result[i].getYear() << " | " << result[i].getTypeLearning()
              << " | " << result[i].getFaculty() << " | "
              << result[i].getSuperman() << " | " << result[i].getCountPeople()
              << "\n";
  }
}
// Для разделения базы на три файла. После этого удаляется исходная база
void Database::splitByType() {
  if (groups.empty()) {
    std::cout << "База данных пуста!" << std::endl;
    return;
  }

  std::ofstream bachelor("../files_csv/bachelor.csv");
  std::ofstream specialist("../files_csv/specialist.csv");
  std::ofstream master("../files_csv/master.csv");

  for (int i = 0; i < groups.size(); i++) {
    std::string line = groups[i].getGroupName() + "," +
                       std::to_string(groups[i].getYear()) + "," +
                       groups[i].getTypeLearning() + "," +
                       groups[i].getFaculty() + "," + groups[i].getSuperman() +
                       "," + std::to_string(groups[i].getCountPeople()) + "\n";

    if (groups[i].getTypeLearning() == 'B') {
      bachelor << line;
    } else if (groups[i].getTypeLearning() == 'S') {
      specialist << line;
    } else if (groups[i].getTypeLearning() == 'M') {
      master << line;
    }
  }

  bachelor.close();
  specialist.close();
  master.close();

  groups.clear();

  std::cout << "Данные разделены по файлам!" << std::endl;
  std::cout << "bachelor.csv, specialist.csv, master.csv" << std::endl;
}