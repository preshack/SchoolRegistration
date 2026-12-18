# School Registration System

## Project Overview

This is a console application for COMP SCI 330 that manages a small school course registration system for one session. It lets a user add students and instructors, create course sections, enroll and drop students, record or change grades, and view rosters, transcripts, GPAs, people and courses. All data is kept in memory and is cleared when the program exits.

The program is written in standard C++11 and split across separate header and implementation files. The main menu uses a loop and switch statement. It uses classes, inheritance, virtual functions, dynamic memory allocation and a simple function template.

## Project scope

This repository implements the School Registration System. The team should use a proposal and grading rubric that match this scope and confirm any topic change with the instructor before submission.

## Team Members and Responsibilities

| Member | Assigned files | Assigned responsibilities | Completed contributions |
| --- | --- | --- | --- |
| Preshak Bhattarai | `main.cpp`, `Registration.h`, `Registration.cpp` | Menu-driven application, input validation, registration management, integration and documentation, UML class diagram | Implemented the menu and input checks in `main.cpp`, implemented the `Registration` class, added the UML diagram, README and `.gitignore`, compiled the full project with all team files and ran the console tests |
| Shahin | `Person.h`, `Person.cpp`, `Student.h`, `Student.cpp`, `Instructor.h`, `Instructor.cpp` | Person base class, shared IDs, student and instructor roles, display formats | Implemented Person, Student and Instructor; all six assigned files are present in the merged repository. |
| Dhrut | `Course.h`, `Course.cpp`, `Transcript.h`, `Transcript.cpp` | Course sections, seat limits, enrollment and drops, grade storage and credit-weighted GPA | Implemented Course and Transcript; all four assigned files are present in the merged repository. |


## Features

1. Add a student and assign the next shared ID.
2. Add an instructor and assign the next shared ID.
3. Create a course section with a code, title, credits, seat limit and instructor.
4. Enroll a student in a course section.
5. Drop a student from a course section.
6. Record or change a letter grade.
7. Display a class roster with each enrolled student's grade.
8. Display a student's transcript and GPA.
9. List all students and instructors.
10. List all course sections.
0. Exit the program.

## UML Class Diagram

![UML Class Diagram](Registration_UML.png)

[Download Editable UML Diagram](Registration_UML.drawio)

## Class Structure

| Class | Purpose |
| --- | --- |
| `Person` | Abstract base class that stores the shared `name` and `id` of a person and assigns IDs from one static sequence. It declares a pure virtual `display()` function and a virtual destructor. |
| `Student` | Inherits from `Person`. Adds a `major` and owns a `Transcript` object. It can update its major and shows its own display format. |
| `Instructor` | Inherits from `Person`. Adds a `department` and can update it. It shows its own display format. |
| `Course` | Represents one course section. Stores the code, title, credits, capacity, a pointer to the instructor and a dynamic array of enrolled `Student` pointers. Handles enrollment, drops, rosters and grade recording. |
| `Transcript` | Stores a student's course codes, credits and grades in parallel arrays up to 30 courses. Adds and removes courses, records or corrects grades and calculates a credit-weighted GPA. |
| `Registration` | Owns all students, instructors and courses for the session. Creates and deletes them, looks them up by ID or code, and lists people and sections. It also stores the mixed `Person*` array used for polymorphic display. |

## Object-Oriented Programming Concepts

- **Encapsulation:** Each class keeps its data members private and changes them through public member functions such as `setName`, `setMajor`, `setDepartment`, `enroll`, `drop` and `setGrade`. Course and Registration use controlled operations rather than unrestricted setters for seat counts, IDs or owned pointers. Transcript uses `addCourse`, `dropCourse` and `setGrade` to keep its arrays consistent. All classes provide read access through getters where appropriate. `Registration` and `Course` also declare their copy constructor and assignment operator private so their owned objects are not copied by accident.
- **Inheritance:** `Student` and `Instructor` publicly inherit from `Person`. Both share the person's ID and name and provide their own versions of `display()`.
- **Composition:** A `Student` owns a `Transcript` member object. `Registration` also owns the objects it creates with `new` and deletes them in its destructor.
- **Aggregation:** A `Course` keeps a pointer to its `Instructor` and an array of `Student*` pointers for its roster. It uses those objects but does not own or delete them; `Registration` owns them.
- **Polymorphism:** `Registration::people` stores both `Student*` and `Instructor*` as `Person*`. Calling `display()` through a `Person*` runs the correct derived version, and the virtual `Person` destructor allows deletion through a base pointer.
- **Abstract classes:** `Person` declares `virtual void display() const = 0;`, so `Person` cannot be instantiated directly and must be used through `Student` or `Instructor`.
- **Dynamic memory allocation:** `Registration` creates students, instructors and courses with `new` and releases them with `delete`. `Course` grows its roster storage with `new[]` and releases the old array with `delete[]`.
- **Function templates:** `main.cpp` defines `template <class T> bool inRange(T value, T low, T high)`. It is used with `int` values for menu numbers and IDs, and with `char` values for letter grades.

## File Structure

Repository layout with all three members' files present:

```
SchoolRegistration/
|-- main.cpp                 Menu, input validation, main loop and function template (Preshak)
|-- Registration.h           Registration class declaration (Preshak)
|-- Registration.cpp         Registration class implementation (Preshak)
|-- Person.h                 Person class declaration (Shahin)
|-- Person.cpp               Person class implementation (Shahin)
|-- Student.h                Student class declaration (Shahin)
|-- Student.cpp              Student class implementation (Shahin)
|-- Instructor.h             Instructor class declaration (Shahin)
|-- Instructor.cpp           Instructor class implementation (Shahin)
|-- Course.h                 Course class declaration (Dhrut)
|-- Course.cpp               Course class implementation (Dhrut)
|-- Transcript.h             Transcript class declaration (Dhrut)
|-- Transcript.cpp           Transcript class implementation (Dhrut)
|-- Registration_UML.drawio  Editable UML class diagram
|-- Registration_UML.png     Exported UML class diagram image
|-- README.md                Project documentation
`-- .gitignore               Ignores compiled files and IDE folders
```

## How to Compile and Run

These steps use Visual Studio Code on Windows with MinGW-w64 and `g++` installed. On macOS or Linux, open a terminal in the repository folder and use:

```sh
g++ -std=c++11 -Wall -Wextra *.cpp -o registration
./registration
```

1. Install MinGW-w64 and make sure the folder containing `g++.exe` is in the Windows `PATH`. Reopen VS Code after changing `PATH`.
2. Open the repository folder in VS Code with **File > Open Folder**.
3. Open a terminal with **Terminal > New Terminal** (PowerShell).
4. Check that the compiler is available:

```powershell
g++ --version
```

5. Compile all seven source files together on one line:

```powershell
g++ -std=c++11 -Wall main.cpp Registration.cpp Person.cpp Student.cpp Instructor.cpp Course.cpp Transcript.cpp -o registration.exe
```

6. Run the program:

```powershell
.\registration.exe
```

All three members' source files must be present in the same folder before the complete application can compile. `main.cpp` needs `Registration`, `Registration.cpp` needs `Student`, `Instructor` and `Course`, and those classes depend on Shahin's and Dhrut's implementations. A missing header gives a compiler error, and a missing `.cpp` file gives an undefined reference error at link time. Do not compile `main.cpp` by itself.

## Sample Output

The following console output was captured from a local run with the full project compiled. Input was piped into the program, so typed answers appear next to the prompts. The menu repeats after every action; repeated menu blocks are omitted below for readability.

```text
School Course Registration
1. Add student       6. Record or change grade
2. Add instructor    7. Class roster
3. Create course     8. Transcript and GPA
4. Enroll student    9. List people
5. Drop course      10. List courses
0. Quit
Choice: Next ID: 1001
Full name: Department: Instructor ID: 1001
Choice: Next ID: 1002
Full name: Major: Student ID: 1002
Choice: Section code: Title: Credits (1-6): Capacity (1-100): Instructor ID: Created CS330.
Choice: Section code: Student ID: Enrolled Maya Rao in CS330.
Choice: Section code: Student ID: Grade (A/B/C/D/F): Grade recorded.
Choice: Section code: Title: Credits (1-6): Capacity (1-100): Instructor ID: Created MATH.
Choice: Section code: Student ID: Enrolled Maya Rao in MATH.
Choice: Section code: Student ID: Grade (A/B/C/D/F): Grade recorded.
Choice: Section code: CS330 - Programming II | Credits: 3 | Instructor: Alex Kim | Enrolled: 1/1
ID | Student | Grade
1002 | Maya Rao | A
Choice: Student ID: Student 1002 | Maya Rao | Major: Math
CS330  Credits: 3  Grade: A
MATH  Credits: 4  Grade: B
GPA: 3.43
Choice: Instructor 1001 | Alex Kim | Department: CS
Student 1002 | Maya Rao | Major: Math
Choice: Sections: 2
CS330 - Programming II | Credits: 3 | Instructor: Alex Kim | Enrolled: 1/1
MATH - Algebra | Credits: 4 | Instructor: Alex Kim | Enrolled: 1/25
Choice: Session ended.
```

The GPA shown is `(3 credits * 4 points + 4 credits * 3 points) / 7 credits = 3.43`.

## Testing

The project was compiled with `g++ 16.2.0` using `-std=c++11 -Wall` with no warnings. Each test started a fresh process and supplied input through standard input. All 19 test cases passed.

| # | Test case | Input summary (one item per line) | Expected result | Actual verified result |
| --- | --- | --- | --- | --- |
| 1 | Bad menu input | `2x`, a very long number, `-1`, `11`, `0` | Menu rejects all bad choices and asks for a whole number from 0 to 10 | Passed: printed "Enter a whole number from 0 to 10." for each bad choice |
| 2 | Blank name | Add student, blank name, `Maya Rao`, `CS`, list people | Blank name rejected, student created as ID 1001 | Passed: printed "Blank input is invalid." and "Student ID: 1001" |
| 3 | Both roles listed | Add instructor Alex Kim, add student Maya Rao, list people | Instructor 1001 and Student 1002 both appear | Passed: printed "Instructor 1001 \| Alex Kim" and "Student 1002 \| Maya Rao" |
| 4 | Duplicate section | Create CS330, then create `cs330` again | Duplicate code rejected without regard to case | Passed: printed "That section already exists." |
| 5 | Unknown instructor | Create a section for instructor ID 1002 when 1002 is a student | Section not created | Passed: printed "Instructor not found." |
| 6 | Bad credits and seats | Create `abc` with credits `0`, capacity `101`, then valid `4` and `1` | Bad numbers rejected, code uppercased and section created | Passed: printed "from 1 to 6", "from 1 to 100" and "Created ABC." |
| 7 | Unknown section | Choose roster for `missing` | Course not found | Passed: printed "Course not found." |
| 8 | Unknown student | Enroll student ID 1001 when 1001 is an instructor | Student not found | Passed: printed "Student not found." |
| 9 | Empty roster | Show roster of a course with no students | No students enrolled | Passed: printed course line and "No students enrolled." |
| 10 | Duplicate enrollment | Enroll student 1002 in CS330 twice | Second enrollment rejected | Passed: printed "Student is already enrolled." |
| 11 | Full section | Enroll in a 1-seat course, then enroll a second student | Second student rejected | Passed: printed "Course is full." |
| 12 | Ungraded course | Enroll student 1002 and show transcript | Course listed with grade `-` and GPA not available | Passed: printed "GPA: N/A" |
| 13 | Drop from both lists | Enroll, drop, show transcript and roster | Removed from roster and transcript | Passed: printed "Dropped CS330.", "No courses on this transcript." and "Enrolled: 0/1" |
| 14 | Grade without enrollment | Record grade for student 1002 before enrolling | Grade rejected | Passed: printed "Student is not enrolled in this course." |
| 15 | Bad grade input | Enroll, then enter `E` and `AB` as grades | Both rejected with clear messages | Passed: printed "Invalid grade. Use A, B, C, D or F." and "Enter one letter grade." |
| 16 | Graded drop blocked | Enroll, record grade `a`, try to drop | Drop rejected after grade is recorded | Passed: printed "Cannot drop a course after a grade has been recorded." |
| 17 | Correct grade | Enroll, record `a`, change to `F`, show transcript | Grade replaced, GPA recalculated as 0.00 | Passed: printed "GPA: 0.00" |
| 18 | Weighted GPA and roster | Enroll in CS330 (3 credits, grade A) and MATH (4 credits, B), show roster/transcript/people/courses | Roster shows A, GPA is 3.43, sections count is 2 | Passed: printed "1002 \| Maya Rao \| A", "GPA: 3.43" and "Sections: 2" |
| 19 | End input during creation | Choose create course, enter code `CS`, then end input | Program exits cleanly | Passed: printed "Session ended." and exited with code 0 |

## Known Limitations

- Data is stored only in memory for one session. Closing the program loses all students, instructors, courses and grades.
- The program has fixed limits: 100 students, 30 instructors, 30 course sections, 30 courses per transcript, 1 to 100 seats per section and 1 to 6 credits per course.
- Text fields accept at most 80 characters, and blank names, majors and departments are rejected.
- Section codes are unique and case-insensitive. Two sections cannot use the same code, so different sections need different codes such as `CS330-01` and `CS330-02`.
- Grades are limited to A, B, C, D and F on a 4-point scale. Ungraded courses are excluded from the GPA.
- A course with a recorded grade cannot be dropped. The grade can only be changed.
- There are no checks for time conflicts, prerequisites, waitlists or a maximum student course load.
- There are no user accounts or permission levels. Anyone using the console can change records.
- The program relies on text input from the console. Invalid menu choices and numbers are rejected, but the interface does not support editing or deleting people and courses.
