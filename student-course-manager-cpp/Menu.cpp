#include "Menu.h"

#define CYAN    "\033[96m"
#define YELLOW  "\033[93m"
#define GREEN   "\033[92m"
#define MAGENTA "\033[95m"
#define RESET   "\033[0m"
#define BOLD    "\033[1m"
#define DIM     "\033[2m"

void Menu::showMenu()
{
    cout << "\n";
    cout << CYAN << "  ╔══════════════════════════════════════════╗\n";
    cout << "  ║                                          ║\n";
    cout << "  ║       " << BOLD << YELLOW << " STUDENT  COURSE  MANAGER   " << RESET << CYAN << "       ║\n";
    cout << "  ║                                          ║\n";
    cout << "  ╠══════════════════════════════════════════╣\n";
    cout << "  ║  " << RESET << " [1]  Add Student                     " << CYAN << "  ║\n";
    cout << "  ║  " << RESET << " [2]  Remove Student                  " << CYAN << "  ║\n";
    cout << "  ║  " << RESET << " [3]  Search Student                  " << CYAN << "  ║\n";
    cout << "  ║  " << RESET << " [4]  Update Student        " << GREEN << "NEW" << RESET << CYAN << "         ║\n";
    cout << "  ║  " << RESET << " [5]  Display All Students            " << CYAN << "  ║\n";
    cout << "  ╠══════════════════════════════════════════╣\n";
    cout << "  ║  " << RESET << " [6]  Enroll in Course                " << CYAN << "  ║\n";
    cout << "  ║  " << RESET << " [7]  Drop a Course         " << GREEN << "NEW" << RESET << CYAN << "         ║\n";
    cout << "  ║  " << RESET << " [8]  Show Student Courses            " << CYAN << "  ║\n";
    cout << "  ╠══════════════════════════════════════════╣\n";
    cout << "  ║  " << RESET << " [9]  Sort Students by GPA            " << CYAN << "  ║\n";
    cout << "  ║  " << RESET << " [10] Statistics            " << GREEN << "NEW" << RESET << CYAN << "         ║\n";
    cout << "  ╠══════════════════════════════════════════╣\n";
    cout << "  ║  " << RESET << " [11] Save to File                    " << CYAN << "  ║\n";
    cout << "  ║  " << RESET << " [12] Load from File                  " << CYAN << "  ║\n";
    cout << "  ╠══════════════════════════════════════════╣\n";
    cout << "  ║  " << RESET << " [0]  Exit                            " << CYAN << "  ║\n";
    cout << "  ╚══════════════════════════════════════════╝\n" << RESET;
    cout << YELLOW << "  >> Choice: " << RESET;
}

void Menu::run()
{
    // Welcome banner
    cout << "\n";
    cout << GREEN << BOLD;
    cout << "  ╔════════════════════════════════════════════╗\n";
    cout << "  ║      Welcome to Student Course Manager     ║\n";
    cout << "  ╚════════════════════════════════════════════╝\n";
    cout << RESET;

    int choice = -1;
    do
    {
        showMenu();
        cin >> choice;

        if (cin.fail())
        {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "\033[91m  [!] Invalid input. Please enter a number.\n" << RESET;
            continue;
        }

        handleInput(choice);

    } while (choice != 0);
}

void Menu::handleInput(int choice)
{
    cin.ignore();

    switch (choice)
    {
        // ── Add Student ──────────────────────────────────────────────────────
    case 1:
    {
        int    id;
        double gpa;
        string name, email;

        cout << CYAN << "\n  [ Add Student ]\n" << RESET;
        cout << "  Student ID   : "; cin >> id;
        cout << "  Name         : "; cin.ignore(); getline(cin, name);
        cout << "  GPA (0-4.0)  : "; cin >> gpa;
        cout << "  Email        : "; cin.ignore(); getline(cin, email);

        if (gpa < 0.0 || gpa > 4.0)
        {
            cout << "\033[91m  [!] GPA must be between 0.0 and 4.0.\n" << RESET; break;
        }

        manager.AddStudent(Student(id, gpa, name, email));
        break;
    }

    // ── Remove Student ───────────────────────────────────────────────────
    case 2:
    {
        int id;
        cout << CYAN << "\n  [ Remove Student ]\n" << RESET;
        cout << "  Student ID: "; cin >> id;

        if (manager.RemoveStudent(id))
            cout << GREEN << "  [✓] Student removed.\n" << RESET;
        else
            cout << "\033[91m  [!] ID not found.\n" << RESET;
        break;
    }

    // ── Search Student ───────────────────────────────────────────────────
    case 3:
    {
        int id;
        cout << CYAN << "\n  [ Search Student ]\n" << RESET;
        cout << "  Student ID: "; cin >> id;

        Student* s = manager.searchStudent(id);
        if (s) { cout << "\n"; s->display(); }
        else   cout << "\033[91m  [!] Student not found.\n" << RESET;
        break;
    }

    // ── Update Student (NEW) ─────────────────────────────────────────────
    case 4:
    {
        int id;
        cout << CYAN << "\n  [ Update Student ]\n" << RESET;
        cout << "  Student ID: "; cin >> id;

        if (!manager.updateStudent(id))
            cout << "\033[91m  [!] Student not found or update failed.\n" << RESET;
        break;
    }

    // ── Display All ──────────────────────────────────────────────────────
    case 5:
        cout << CYAN << "\n  [ All Students ]\n" << RESET;
        manager.displayAll();
        break;

        // ── Enroll in Course ─────────────────────────────────────────────────
    case 6:
    {
        int    id;
        string course;
        cout << CYAN << "\n  [ Enroll in Course ]\n" << RESET;
        cout << "  Student ID  : "; cin >> id;
        cout << "  Course Name : "; cin.ignore(); getline(cin, course);

        if (manager.enrollInCourse(id, course))
            cout << GREEN << "  [✓] Enrolled in \"" << course << "\" successfully.\n" << RESET;
        else
            cout << "\033[91m  [!] Student not found.\n" << RESET;
        break;
    }

    // ── Drop Course (NEW) ────────────────────────────────────────────────
    case 7:
    {
        int    id;
        string course;
        cout << CYAN << "\n  [ Drop Course ]\n" << RESET;
        cout << "  Student ID  : "; cin >> id;
        cout << "  Course Name : "; cin.ignore(); getline(cin, course);

        if (manager.dropCourse(id, course))
            cout << GREEN << "  [✓] Dropped \"" << course << "\" successfully.\n" << RESET;
        else
            cout << "\033[91m  [!] Student or course not found.\n" << RESET;
        break;
    }

    // ── Show Courses ─────────────────────────────────────────────────────
    case 8:
    {
        int id;
        cout << CYAN << "\n  [ Student Courses ]\n" << RESET;
        cout << "  Student ID: "; cin >> id;
        manager.showCourses(id);
        break;
    }

    // ── Sort by GPA ──────────────────────────────────────────────────────
    case 9:
        manager.sortByGPA();
        break;

        // ── Statistics (NEW) ─────────────────────────────────────────────────
    case 10:
        manager.showStatistics();
        break;

        // ── Save ─────────────────────────────────────────────────────────────
    case 11:
        manager.saveToFile("records.txt");
        break;

        // ── Load ─────────────────────────────────────────────────────────────
    case 12:
        manager.loadFromFile("records.txt");
        break;

        // ── Exit ─────────────────────────────────────────────────────────────
    case 0:
        cout << YELLOW << "\n  Goodbye! See you next time.\n\n" << RESET;
        break;

    default:
        cout << "\033[91m  [!] Invalid choice. Please select 0-12.\n" << RESET;
        break;
    }
}
