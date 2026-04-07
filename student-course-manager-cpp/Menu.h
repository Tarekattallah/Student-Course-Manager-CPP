#pragma once
#ifndef MENU_H_
#define MENU_H_
#include "CourseManager.h"

class Menu
{
private:
    CourseManager manager;
    void showMenu();
    void handleInput(int choice);
public:
    void run();
};

#endif
