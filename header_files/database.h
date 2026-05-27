#ifndef DATABASE_H
#define DATABASE_H

#include "../header_files/group.h"
#include <string>
#include <vector>
// класс для управления безой данных
class Database {
private:
  std::vector<Group> groups;

public:
  Database();

  void loadFromFile(std::string filename);
  void saveToFile(std::string filename);
  void showAll();
  void addGroup();
  void deleteGroup(int index);
  void sortByName();
  void searchByName(std::string name);
  void filterByYear(int from, int to);
  void showByFaculty(std::string faculty);
  void splitByType();
};

#endif