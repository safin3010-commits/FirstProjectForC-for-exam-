#include "../header_files/group.h"

Group::Group() {
  group_name = "";
  year = 0;
  type_learning = 'B';
  faculty = "";
  superman = "";
  count_people = 0;
}

std::string Group::getGroupName() { return group_name; }

int Group::getYear() { return year; }

char Group::getTypeLearning() { return type_learning; }

std::string Group::getFaculty() { return faculty; }

std::string Group::getSuperman() { return superman; }

int Group::getCountPeople() { return count_people; }

void Group::setGroupName(std::string name) { group_name = name; }

void Group::setYear(int y) { year = y; }

void Group::setTypeLearning(char t) { type_learning = t; }

void Group::setFaculty(std::string f) { faculty = f; }

void Group::setSuperman(std::string s) { superman = s; }

void Group::setCountPeople(int c) { count_people = c; }