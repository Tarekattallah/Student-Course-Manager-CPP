#include "CourseManager.h"

#define CYAN    "\033[96m"
#define YELLOW  "\033[93m"
#define GREEN   "\033[92m"
#define RED     "\033[91m"
#define RESET   "\033[0m"
#define BOLD    "\033[1m"

// ─── Add ────────────────────────────────────────────────────────────────────
void CourseManager::AddStudent(Student s)
{
    if (students.count(s.GetId()))
    {
        cout << RED << "  [!] Error: ID " << s.GetId() << " already exists.\n" << RESET;
        return;
    }
    students[s.GetId()] = s;
    saveToFile("records.txt");   // single save — no duplicate append bug
    cout << GREEN << "  [+] Student added successfully.\n" << RESET;
}

// ─── Remove ─────────────────────────────────────────────────────────────────
bool CourseManager::RemoveStudent(int id)
{
    bool removed = students.erase(id) > 0;
    if (removed) saveToFile("records.txt");
    return removed;
}

// ─── Search ─────────────────────────────────────────────────────────────────
Student* CourseManager::searchStudent(int id)
{
    auto it = students.find(id);
    if (it != students.end()) return &it->second;
    return nullptr;
}

// ─── Update (NEW) ────────────────────────────────────────────────────────────
bool CourseManager::updateStudent(int id)
{
    Student* s = searchStudent(id);
    if (!s) return false;

    cout << CYAN << "\n  What would you like to update?\n" << RESET;
    cout << "  [1] Name\n  [2] Email\n  [3] GPA\n  Choice: ";

    int choice;
    cin >> choice;
    cin.ignore();

    switch (choice)
    {
    case 1:
    {
        string name;
        cout << "  New Name: ";
        getline(cin, name);
        s->SetName(name);
        break;
    }
    case 2:
    {
        string email;
        cout << "  New Email: ";
        getline(cin, email);
        s->SetEmail(email);
        break;
    }
    case 3:
    {
        double gpa;
        cout << "  New GPA (0.0 - 4.0): ";
        cin >> gpa;
        if (gpa < 0.0 || gpa > 4.0)
        {
            cout << RED << "  [!] Invalid GPA.\n" << RESET;
            return false;
        }
        s->SetGPA(gpa);
        break;
    }
    default:
        cout << RED << "  [!] Invalid choice.\n" << RESET;
        return false;
    }

    saveToFile("records.txt");
    cout << GREEN << "  [✓] Student updated successfully.\n" << RESET;
    return true;
}

// ─── Display All ─────────────────────────────────────────────────────────────
void CourseManager::displayAll() const
{
    if (students.empty())
    {
        cout << YELLOW << "  [~] No students registered.\n" << RESET;
        return;
    }
    cout << CYAN << BOLD << "\n  Total students: " << students.size() << "\n\n" << RESET;
    for (const auto& pair : students)
        pair.second.display();
}

// ─── Sort ────────────────────────────────────────────────────────────────────
void CourseManager::sortByGPA()
{
    if (students.empty())
    {
        cout << YELLOW << "  [~] No students registered.\n" << RESET;
        return;
    }

    vector<Student> v;
    for (auto& p : students) v.push_back(p.second);

    sort(v.begin(), v.end(),
        [](const Student& a, const Student& b) { return a.GetGPA() > b.GetGPA(); });

    cout << CYAN << BOLD << "\n  Students ranked by GPA (highest first):\n\n" << RESET;
    int rank = 1;
    for (const Student& s : v)
    {
        cout << YELLOW << "  #" << rank++ << RESET << "\n";
        s.display();
    }
}

// ─── Statistics (NEW) ────────────────────────────────────────────────────────
void CourseManager::showStatistics() const
{
    if (students.empty())
    {
        cout << YELLOW << "  [~] No students registered.\n" << RESET;
        return;
    }

    int    total = (int)students.size();
    double sum = 0.0;
    double highest = -1.0;
    double lowest = 5.0;
    string topName, bottomName;
    int    enrolled = 0;

    for (const auto& p : students)
    {
        double gpa = p.second.GetGPA();
        sum += gpa;
        if (gpa > highest) { highest = gpa; topName = p.second.GetName(); }
        if (gpa < lowest) { lowest = gpa; bottomName = p.second.GetName(); }
        if (!p.second.GetCourse().empty()) enrolled++;
    }

    double avg = sum / total;

    cout << CYAN << "\n  +============= Statistics =============+\n" << RESET;
    cout << "  |  Total Students    : " << BOLD << total << RESET << "\n";
    cout << "  |  Average GPA       : " << BOLD << avg << RESET << "\n";
    cout << "  |  Highest GPA       : " << GREEN << highest << RESET
        << "  (" << topName << ")\n";
    cout << "  |  Lowest GPA        : " << RED << lowest << RESET
        << "  (" << bottomName << ")\n";
    cout << "  |  With Courses      : " << BOLD << enrolled << RESET << " / " << total << "\n";
    cout << CYAN << "  +======================================+\n" << RESET;
}

// ─── Enroll ──────────────────────────────────────────────────────────────────
bool CourseManager::enrollInCourse(int id, string course)
{
    Student* s = searchStudent(id);
    if (!s) return false;
    s->EnrollCourse(course);
    saveToFile("records.txt");
    return true;
}

// ─── Drop Course (NEW) ───────────────────────────────────────────────────────
bool CourseManager::dropCourse(int id, string course)
{
    Student* s = searchStudent(id);
    if (!s) return false;
    bool dropped = s->DropCourse(course);
    if (dropped) saveToFile("records.txt");
    return dropped;
}

// ─── Show Courses ────────────────────────────────────────────────────────────
void CourseManager::showCourses(int id)
{
    Student* s = searchStudent(id);
    if (!s) { cout << RED << "  [!] Student not found.\n" << RESET; return; }

    const set<string> courses = s->GetCourse();
    cout << CYAN << "\n  Courses for " << BOLD << s->GetName() << RESET << CYAN << ":\n" << RESET;
    if (courses.empty())
        cout << YELLOW << "  [~] No courses enrolled.\n" << RESET;
    else
        for (const string& c : courses)
            cout << "     > " << c << "\n";
}

// ─── Save ────────────────────────────────────────────────────────────────────
void CourseManager::saveToFile(string filename)
{
    ofstream f(filename, ios::out);
    if (!f.is_open())
    {
        cout << RED << "  [!] Could not open file for saving.\n" << RESET;
        return;
    }
    for (auto& pair : students)
    {
        Student& st = pair.second;
        f << st.GetId() << "|" << st.GetName() << "|"
            << st.GetEmail() << "|" << st.GetGPA() << "|";
        const set<string> courses = st.GetCourse();
        int i = 0;
        for (const string& c : courses)
        {
            f << c;
            if (++i < (int)courses.size()) f << ",";
        }
        f << "\n";
    }
    f.close();
    cout << GREEN << "  [✓] Saved to " << filename << "\n" << RESET;
}

// ─── Load ────────────────────────────────────────────────────────────────────
void CourseManager::loadFromFile(string filename)
{
    ifstream f(filename, ios::in);
    if (!f.is_open())
    {
        cout << RED << "  [!] Could not open file for loading.\n" << RESET;
        return;
    }

    students.clear();
    string line;
    int count = 0;

    while (getline(f, line))
    {
        if (line.empty()) continue;
        stringstream ss(line);
        string token;

        getline(ss, token, '|'); int    id = stoi(token);
        string name;  getline(ss, name, '|');
        string email; getline(ss, email, '|');
        getline(ss, token, '|'); double gpa = stod(token);

        Student st(id, gpa, name, email);

        string coursesStr;
        getline(ss, coursesStr);
        stringstream cs(coursesStr);
        string course;
        while (getline(cs, course, ','))
            if (!course.empty()) st.EnrollCourse(course);

        students[id] = st;
        count++;
    }

    f.close();
    cout << GREEN << "  [✓] Loaded " << count << " student(s) from " << filename << "\n" << RESET;
}
