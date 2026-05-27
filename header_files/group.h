#ifndef GROUP_H
#define GROUP_H

#include <string>
// Класс для описания одной группы
class Group {
private:
  std::string group_name;
  int year;
  char type_learning;
  std::string faculty;
  std::string superman;
  int count_people;

public:
  Group();

  std::string getGroupName();
  int getYear();
  char getTypeLearning();
  std::string getFaculty();
  std::string getSuperman();
  int getCountPeople();

  void setGroupName(std::string name);
  void setYear(int y);
  void setTypeLearning(char t);
  void setFaculty(std::string f);
  void setSuperman(std::string s);
  void setCountPeople(int c);
};

#endif