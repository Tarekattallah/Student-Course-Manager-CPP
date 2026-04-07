<div align="center">

<img src="https://readme-typing-svg.demolab.com?font=Fira+Code&weight=700&size=28&pause=1000&color=00B4D8&center=true&vCenter=true&width=600&lines=Student+Course+Management+System;C%2B%2B+%7C+OOP+%7C+File+I%2FO+%7C+ANSI+Colors" alt="Typing SVG" />

<br/>

![C++](https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=c%2B%2B&logoColor=white)
![OOP](https://img.shields.io/badge/OOP-Inheritance-6A0DAD?style=for-the-badge)
![Platform](https://img.shields.io/badge/Platform-Windows%20%7C%20Linux%20%7C%20macOS-0078D4?style=for-the-badge)
![Version](https://img.shields.io/badge/Version-2.0-success?style=for-the-badge)
![Status](https://img.shields.io/badge/Status-Active-brightgreen?style=for-the-badge)

<br/>

> **A C++ console application for managing students, courses, GPA records, and statistics — built with OOP, full file persistence, and a redesigned colorful terminal UI.**

<br/>

</div>

---

## 📌 Table of Contents

- [✨ Features](#-features)
- [🆕 What's New in v2.0](#-whats-new-in-v20)
- [🐛 Bugs Fixed](#-bugs-fixed)
- [🏗️ Project Structure](#️-project-structure)
- [📐 Class Architecture](#-class-architecture)
- [🎨 Terminal UI](#-terminal-ui)
- [⚙️ How to Compile & Run](#️-how-to-compile--run)
- [💾 Data File Format](#-data-file-format)
- [📋 Full Feature List](#-full-feature-list)
- [🚀 Future Improvements](#-future-improvements)

---

## ✨ Features

| # | Feature | Description |
|---|---------|-------------|
| 1 | **Add Student** | Register with ID, Name, GPA (0.0–4.0), Email |
| 2 | **Remove Student** | Delete a student by ID |
| 3 | **Search Student** | Find and display a student card by ID |
| 4 | **Update Student** 🆕 | Edit Name, Email, or GPA for existing student |
| 5 | **Display All** | Show all students with total count |
| 6 | **Enroll in Course** | Add a course to student (auto-deduplication via `set`) |
| 7 | **Drop a Course** 🆕 | Remove a specific course from a student |
| 8 | **Show Courses** | List all enrolled courses for a student |
| 9 | **Sort by GPA** | Rank students highest → lowest GPA |
| 10 | **Statistics** 🆕 | Avg GPA, top student, lowest GPA, enrollment count |
| 11 | **Save to File** | Persist all data to `records.txt` |
| 12 | **Load from File** | Restore data from `records.txt` |
| 0 | **Exit** | Quit cleanly |

---

## 🆕 What's New in v2.0

### v1.0 → v2.0 Comparison

| | v1.0 | v2.0 |
|--|------|------|
| **Menu style** | `====` plain borders | `╔══╗` Unicode box + ANSI colors |
| **Colors** | None | Full ANSI color scheme |
| **Student card** | `----` dividers | `+----+` card with GPA badge |
| **Update** | ❌ Not available | ✅ Edit Name / Email / GPA |
| **Drop course** | ❌ Not available | ✅ Remove a course |
| **Statistics** | ❌ Not available | ✅ Full stats panel |
| **Data file** | `database.txt` (had duplicate bug) | `records.txt` (fixed, single write) |
| **Error messages** | Plain text | `[!]` red prefix / `[✓]` green |
| **Exit option** | `10` | `0` (standard convention) |
| **Menu options** | 9 options | 13 options |

---

## 🐛 Bugs Fixed

Three bugs were found and fixed from the original v1.0 code:

### Bug 1 — Duplicate Data on Every Add

```cpp
// ❌ v1.0 — called BOTH functions, writing each student twice to disk
void CourseManager::AddStudent(Student s) {
    students[s.GetId()] = s;
    saveToFile("database.txt");       // rewrites everything
    appendStudentToFile("database.txt", s);  // then appends again → DUPLICATE
}

// ✅ v2.0 — single write only
void CourseManager::AddStudent(Student s) {
    students[s.GetId()] = s;
    saveToFile("records.txt");        // one call, no duplicates
}
```

> This bug was visible in the original `database.txt` — each student appeared **twice**.

---

### Bug 2 — Dead Code After `return`

```cpp
// ❌ v1.0 — unreachable code after return statement
Student* CourseManager::searchStudent(int id) {
    auto it = students.find(id);
    if (it != students.end())
        return &it->second;
    return nullptr;

    ifstream data("database.txt");   // ← NEVER EXECUTES (dead code)
    if (!data.is_open())
        return nullptr;
}

// ✅ v2.0 — removed dead block
Student* CourseManager::searchStudent(int id) {
    auto it = students.find(id);
    if (it != students.end()) return &it->second;
    return nullptr;
}
```

---

### Bug 3 — Wrong Guard Logic in `appendStudentToFile()`

```cpp
// ❌ v1.0 — condition is NEVER true for std::map (keys are unique)
void CourseManager::appendStudentToFile(string filename, Student& stud) {
    if (students.count(stud.GetId()) > 1)  // map can never have count > 1
    {
        // this block never ran — guard was useless
    }
}

// ✅ v2.0 — removed the function entirely (root cause was dual-write design)
```

---

## 🏗️ Project Structure

```
StudentCourseManager/
│
├── main.cpp                 # Entry point
├── Person.h / Person.cpp    # Base class (name, email)
├── Student.h / Student.cpp  # Inherits Person (ID, GPA, courses, ANSI display)
├── CourseManager.h / .cpp   # Core business logic (map<int,Student>, file I/O)
├── Menu.h / Menu.cpp        # Terminal UI (Unicode box, ANSI colors, input)
│
└── records.txt              # Auto-generated data file
```

---

## 📐 Class Architecture

```
         ┌──────────────────┐
         │      Person      │  ← Base Class
         │  # m_name        │
         │  # m_email       │
         │  + display()     │  virtual
         └────────┬─────────┘
                  │  inherits
         ┌────────▼─────────┐
         │     Student      │
         │  - m_id          │
         │  - m_GPA         │
         │  - courses (set) │
         │  + display()     │  override + ANSI colors
         │  + DropCourse()  │  NEW in v2.0
         └────────┬─────────┘
                  │  stored in map<int, Student>
         ┌────────▼─────────┐
         │  CourseManager   │  ← Business Logic Layer
         │  + AddStudent()  │
         │  + updateStudent()│  NEW in v2.0
         │  + dropCourse()  │  NEW in v2.0
         │  + showStatistics()│  NEW in v2.0
         │  + saveToFile()  │  (fixed — single write)
         └────────┬─────────┘
                  │  used by
         ┌────────▼─────────┐
         │      Menu        │  ← UI Layer
         │  + showMenu()    │  Unicode ╔══╗ + ANSI
         │  + handleInput() │
         └──────────────────┘
```

---

## 🎨 Terminal UI

The interface was completely redesigned in v2.0 with Unicode box-drawing characters and ANSI color codes:

```
  ╔══════════════════════════════════════════╗
  ║                                          ║
  ║   STUDENT  COURSE  MANAGER  v2.0         ║
  ║                                          ║
  ╠══════════════════════════════════════════╣
  ║  [1]  Add Student                        ║
  ║  [2]  Remove Student                     ║
  ║  [3]  Search Student                     ║
  ║  [4]  Update Student        NEW          ║
  ║  [5]  Display All Students               ║
  ╠══════════════════════════════════════════╣
  ║  [6]  Enroll in Course                   ║
  ║  [7]  Drop a Course         NEW          ║
  ║  [8]  Show Student Courses               ║
  ╠══════════════════════════════════════════╣
  ║  [9]  Sort Students by GPA               ║
  ║  [10] Statistics            NEW          ║
  ╠══════════════════════════════════════════╣
  ║  [11] Save to File                       ║
  ║  [12] Load from File                     ║
  ╠══════════════════════════════════════════╣
  ║  [0]  Exit                               ║
  ╚══════════════════════════════════════════╝
  >> Choice: _
```

**Student card display:**

```
  +------------------------------------------+
  |  Student #101
  |  Name   : Mohamed Ali
  |  Email  : m.ali@uni.edu
  |  GPA    : 3.8  [Excellent]
  |  Courses: [Math] [Physics] [CS101]
  +------------------------------------------+
```

**GPA badge system:**

| Range | Label | Color |
|-------|-------|-------|
| 3.7 – 4.0 | `Excellent` | 🟢 Green |
| 3.0 – 3.6 | `Good` | 🔵 Cyan |
| 2.0 – 2.9 | `Average` | 🟡 Yellow |
| 0.0 – 1.9 | `Poor` | 🔴 Red |

**ANSI color scheme:**

```cpp
#define CYAN    "\033[96m"   // borders, section headers
#define YELLOW  "\033[93m"   // title, student IDs
#define GREEN   "\033[92m"   // success [✓], Excellent badge
#define RED     "\033[91m"   // errors [!], Poor badge
#define MAGENTA "\033[95m"   // course names
#define RESET   "\033[0m"    // always reset after each segment
```

---

## ⚙️ How to Compile & Run

### Windows — Visual Studio

1. Create a new **Console Application** project
2. Add all `.h` and `.cpp` files to the project
3. Make sure the **Windows Terminal** or **VS 2019/2022** is used (ANSI colors require virtual terminal processing)
4. Press `Ctrl+F5` to run

### Linux / macOS — GCC

```bash
# Compile
g++ -std=c++17 -o StudentSys main.cpp Person.cpp Student.cpp CourseManager.cpp Menu.cpp

# Run
./StudentSys
```

### Windows — MinGW / PowerShell

```bash
g++ -std=c++17 -o StudentSys.exe main.cpp Person.cpp Student.cpp CourseManager.cpp Menu.cpp
.\StudentSys.exe
```

> **Note:** ANSI colors work automatically in Linux/macOS terminals. On Windows, use **Windows Terminal** or enable virtual terminal processing for full color support.

---

## 💾 Data File Format

All data is auto-saved to `records.txt` after every operation. Format:

```
ID|Name|Email|GPA|course1,course2,course3
```

**Example:**

```
101|Mohamed Ali|m.ali@uni.edu|3.8|Math,Physics,CS101
102|Sara Ahmed|sara@uni.edu|2.5|
103|Khaled Omar|k.omar@uni.edu|3.2|DataStructures,Algorithms
```

- Fields are separated by `|`
- Courses are comma-separated inside the last field
- If no courses enrolled, the courses field is left empty
- File is rewritten entirely on every change (no append — avoids duplicates)

---

## 📋 Full Feature List

<details>
<summary><strong>Click to expand full feature details</strong></summary>

### 🆕 Update Student `[4]`

Allows editing an existing student's data without removing and re-adding:

- Choose to update **Name**, **Email**, or **GPA**
- GPA is validated to stay within `0.0 – 4.0`
- Changes are saved to `records.txt` immediately

### 🆕 Drop Course `[7]`

Removes a specific course from a student's enrollment:

- Enter Student ID + Course Name
- Uses `set::erase()` — returns false if course not found
- File updated after successful drop

### 🆕 Statistics `[10]`

Displays a full stats panel:

```
  +============= Statistics =============+
  |  Total Students    : 5
  |  Average GPA       : 3.12
  |  Highest GPA       : 3.9  (Ahmed)
  |  Lowest GPA        : 1.8  (Omar)
  |  With Courses      : 4 / 5
  +======================================+
```

</details>

---

## 🚀 Future Improvements

- [ ] Search student by **Name** (partial match)
- [ ] Filter students by **GPA range**
- [ ] Add **credit hours** per course
- [ ] **Course class** with max capacity and enrolled list
- [ ] Export formatted **report to .txt**
- [ ] Simple **login system** (Admin / Student roles)
- [ ] Port to a **GUI** using Qt or a web frontend

---

## 🤝 Contributing

Pull requests are welcome. For major changes, please open an issue first to discuss what you would like to change.

---

## 📄 License

This project is open source and available under the [MIT License](LICENSE).
---

<div align="center">

**Developed by:** Altarek Mohamed Alsaied Twfiek &nbsp;|&nbsp; 📞 +201061258009 &nbsp;|&nbsp; 📅 March 2026

</div>

---

<div align="center">

Made with ❤️ — C++ OOP Project

</div>
