/*
    Purpose: Read menu choices and run the school registration system.
    Authors: Preshak, Shahin, Dhrut
*/
#include <iostream>
#include <string>
#include <cctype>
#include "Registration.h"
using namespace std;

/* Check a number or a letter against two limits (used with int and char). */
template <class T>
bool inRange(T value, T low, T high)
{
    return value >= low && value <= high;
}

/* Read a full line, trimming outer spaces and keeping spaces inside names. */
bool readText(const string& prompt, string& text)
{
    while (true)
    {
        cout << prompt;
        if (!getline(cin, text))
            return false;
        if (text.length() <= 80)
        {
            int first = 0;
            int last = static_cast<int>(text.length()) - 1;
            while (first <= last && (text[first] == ' ' || text[first] == '\t'))
                first++;
            while (last >= first && (text[last] == ' ' || text[last] == '\t' || text[last] == '\r'))
                last--;
            if (first <= last)
            {
                text = text.substr(first, last - first + 1);
                return true;
            }
        }
        cout << "Enter 1 to 80 characters. Blank input is invalid." << endl;
    }
}

/* Check every digit so input such as 2abc cannot select option 2. */
bool readNumber(const string& prompt, int low, int high, int& value)
{
    string text;
    while (readText(prompt, text))
    {
        value = 0;
        bool valid = true;
        for (int i = 0; i < static_cast<int>(text.length()); i++)
        {
            if (text[i] < '0' || text[i] > '9')
            {
                valid = false;
                break;
            }
            value = value * 10 + (text[i] - '0');
            if (value > high)
            {
                valid = false;
                break;
            }
        }
        if (valid && inRange(value, low, high))
            return true;
        cout << "Enter a whole number from " << low << " to " << high << "." << endl;
    }
    return false;
}

/* Keep section codes and grades consistent. */
void makeUpper(string& text)
{
    for (int i = 0; i < static_cast<int>(text.length()); i++)
    {
        unsigned char letter = text[i];
        text[i] = toupper(letter);
    }
}

/* Display the available actions. */
void menu()
{
    cout << "\nSchool Course Registration\n"
         << "1. Add student       6. Record or change grade\n"
         << "2. Add instructor    7. Class roster\n"
         << "3. Create course     8. Transcript and GPA\n"
         << "4. Enroll student    9. List people\n"
         << "5. Drop course      10. List courses\n"
         << "0. Quit\n";
}

/* Use the same ID sequence for both roles. */
void addPerson(Registration& school, int choice)
{
    string name, field;
    cout << "Next ID: " << Person::getNextID() << endl;
    if (!readText("Full name: ", name))
        return;
    if (choice == 1)
    {
        if (readText("Major: ", field))
            school.addStudent(name, field);
    }
    else if (readText("Department: ", field))
        school.addInstructor(name, field);
}

/* Gather the section details before changing the registry. */
void createCourse(Registration& school)
{
    string code, title;
    int credits, capacity, id;
    if (!readText("Section code: ", code) || !readText("Title: ", title) ||
        !readNumber("Credits (1-6): ", 1, 6, credits) ||
        !readNumber("Capacity (1-100): ", 1, 100, capacity) ||
        !readNumber("Instructor ID: ", 1, 9999, id))
        return;
    makeUpper(code);
    school.addCourse(code, title, credits, capacity, id);
}

/* Look up a student before reading or changing a registration. */
Student* selectStudent(Registration& school)
{
    int id;
    if (!readNumber("Student ID: ", 1, 9999, id))
        return nullptr;
    Student* student = school.findStudent(id);
    if (student == nullptr)
        cout << "Student not found." << endl;
    return student;
}

/* Handle all actions that start with a section code. */
void courseAction(Registration& school, int choice)
{
    string code;
    if (!readText("Section code: ", code))
        return;
    makeUpper(code);
    Course* course = school.findCourse(code);
    if (course == nullptr)
    {
        cout << "Course not found." << endl;
        return;
    }
    if (choice == 7)
    {
        course->printRoster();
        return;
    }
    Student* student = selectStudent(school);
    if (student == nullptr)
        return;
    int id = student->getID();
    if (choice == 4)
    {
        if (course->enroll(*student))
            cout << "Enrolled " << student->getName() << " in " << code << "." << endl;
    }
    else if (choice == 5)
    {
        if (course->drop(id))
            cout << "Dropped " << code << "." << endl;
    }
    else
    {
        string grade;
        if (!readText("Grade (A/B/C/D/F): ", grade))
            return;
        makeUpper(grade);
        if (grade.length() != 1)
            cout << "Enter one letter grade." << endl;
        else if (!inRange(grade[0], 'A', 'D') && grade[0] != 'F')
            cout << "Invalid grade. Use A, B, C, D or F." << endl;
        else if (course->recordGrade(id, grade[0]))
            cout << "Grade recorded." << endl;
    }
}

/* Repeat until the user quits or the input stream closes. */
int main()
{
    Registration school;
    int choice;
    while (cin)
    {
        menu();
        if (!readNumber("Choice: ", 0, 10, choice) || choice == 0)
            break;
        switch (choice)
        {
            case 1:
            case 2:
                addPerson(school, choice);
                break;

            case 3:
                createCourse(school);
                break;

            case 4:
            case 5:
            case 6:
            case 7:
                courseAction(school, choice);
                break;

            case 8:
            {
                Student* student = selectStudent(school);
                if (student != nullptr)
                {
                    student->display();
                    student->getTranscript().display();
                }
                break;
            }

            case 9:
                school.listPeople();
                break;

            case 10:
                school.listCourses();
                break;
        }
    }
    cout << "Session ended." << endl;
    return 0;
}
