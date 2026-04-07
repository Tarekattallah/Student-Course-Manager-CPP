#include "Student.h"

// ANSI color codes
#define CYAN    "\033[96m"
#define YELLOW  "\033[93m"
#define GREEN   "\033[92m"
#define MAGENTA "\033[95m"
#define RESET   "\033[0m"
#define BOLD    "\033[1m"

Student::Student()
    : Person("", ""), m_id(0), m_GPA(0.0) {
}

Student::Student(int id, double gpa, string name, string email)
    : Person(name, email), m_id(id), m_GPA(gpa) {
}

void   Student::SetId(int id) { m_id = id; }
void   Student::SetGPA(double gpa) { m_GPA = gpa; }
int    Student::GetId()    const { return m_id; }
double Student::GetGPA()   const { return m_GPA; }
set<string> Student::GetCourse() const { return courses; }

void Student::EnrollCourse(string course)
{
    courses.insert(course);
}

bool Student::DropCourse(string course)
{
    return courses.erase(course) > 0;
}

void Student::display() const
{
    // GPA grade label
    string grade;
    if (m_GPA >= 3.7) grade = GREEN + string("Excellent") + RESET;
    else if (m_GPA >= 3.0) grade = CYAN + string("Good") + RESET;
    else if (m_GPA >= 2.0) grade = YELLOW + string("Average") + RESET;
    else                   grade = "\033[91m" + string("Poor") + RESET;

    cout << CYAN << "  +------------------------------------------+\n" << RESET;
    cout << CYAN << "  |  " << BOLD << YELLOW << "Student #" << m_id << RESET << "\n";
    cout << CYAN << "  |  " << RESET << "Name   : " << BOLD << m_name << RESET << "\n";
    cout << CYAN << "  |  " << RESET << "Email  : " << m_email << "\n";
    cout << CYAN << "  |  " << RESET << "GPA    : " << BOLD << m_GPA << RESET
        << "  [" << grade << "]\n";
    cout << CYAN << "  |  " << RESET << "Courses: ";
    if (courses.empty())
        cout << MAGENTA << "None enrolled" << RESET;
    else
        for (const string& c : courses)
            cout << MAGENTA << "[" << c << "] " << RESET;
    cout << "\n";
    cout << CYAN << "  +------------------------------------------+\n" << RESET;
}
