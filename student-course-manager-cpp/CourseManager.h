#pragma once
#ifndef COURSEMANAGER_H_
#define COURSEMANAGER_H_
#include "Student.h"
#include <map>
#include <vector>
#include <algorithm>
#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
using namespace std;

class CourseManager
{
private:
    map<int, Student> students;

public:
    void    AddStudent(Student s);
    bool    RemoveStudent(int id);
    Student* searchStudent(int id);
    bool    updateStudent(int id);          // NEW

    void displayAll()    const;
    void sortByGPA();
    void showStatistics() const;            // NEW

    bool enrollInCourse(int id, string course);
    bool dropCourse(int id, string course); // NEW
    void showCourses(int id);

    void saveToFile(string filename);
    void loadFromFile(string filename);
};

#endif
