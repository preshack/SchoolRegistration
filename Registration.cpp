/*
    Purpose: Create, find, display and release registration records.
    Authors: Preshak, Shahin, Dhrut
*/
#include "Registration.h"
#include <iostream>
using namespace std;

/* Only the first count entries of each array are in use. */
Registration::Registration() : studentCount(0), instructorCount(0), courseCount(0)
{
    for (int i = 0; i < 100; i++)
        students[i] = nullptr;
    for (int i = 0; i < 30; i++)
    {
        instructors[i] = nullptr;
        courses[i] = nullptr;
    }
    for (int i = 0; i < 130; i++)
        people[i] = nullptr;
}

/* The people array owns both kinds of people. Delete each person once. */
Registration::~Registration()
{
    for (int i = 0; i < courseCount; i++)
        delete courses[i];
    for (int i = 0; i < studentCount + instructorCount; i++)
        delete people[i];
}

/* Return the number of sections. */
int Registration::getCourseCount() const
{
    return courseCount;
}

/* Save the same student address in both lists. */
void Registration::addStudent(const string& name, const string& major)
{
    if (studentCount == 100 || name.empty() || major.empty())
    {
        cout << "Student limit reached or missing information." << endl;
        return;
    }
    Student* student = new Student(name, major);
    students[studentCount] = student;
    people[studentCount + instructorCount] = student;
    studentCount++;
    cout << "Student ID: " << student->getID() << endl;
}

/* Save the same instructor address in both lists. */
void Registration::addInstructor(const string& name, const string& department)
{
    if (instructorCount == 30 || name.empty() || department.empty())
    {
        cout << "Instructor limit reached or missing information." << endl;
        return;
    }
    Instructor* teacher = new Instructor(name, department);
    instructors[instructorCount] = teacher;
    people[studentCount + instructorCount] = teacher;
    instructorCount++;
    cout << "Instructor ID: " << teacher->getID() << endl;
}

/* Check the section and instructor before allocating a course. */
void Registration::addCourse(const string& code, const string& title,
                             int credits, int capacity, int instructorID)
{
    Instructor* teacher = nullptr;
    for (int i = 0; i < instructorCount; i++)
    {
        if (instructors[i]->getID() == instructorID)
        {
            teacher = instructors[i];
            break;
        }
    }
    if (teacher == nullptr)
        cout << "Instructor not found." << endl;
    else if (findCourse(code) != nullptr)
        cout << "That section already exists." << endl;
    else if (courseCount == 30)
        cout << "Course limit reached." << endl;
    else if (code.empty() || title.empty() || credits < 1 || credits > 6 ||
             capacity < 1 || capacity > 100)
        cout << "Invalid course information." << endl;
    else
    {
        courses[courseCount] = new Course(code, title, credits, capacity, *teacher);
        courseCount++;
        cout << "Created " << code << "." << endl;
    }
}

/* Use the same search as the instructor lookup. */
Student* Registration::findStudent(int id) const
{
    for (int i = 0; i < studentCount; i++)
    {
        if (students[i]->getID() == id)
            return students[i];
    }
    return nullptr;
}

/* Return the section with this code, or a null pointer. */
Course* Registration::findCourse(const string& code) const
{
    for (int i = 0; i < courseCount; i++)
    {
        if (courses[i]->getCode() == code)
            return courses[i];
    }
    return nullptr;
}

/* Each person's own display function runs through a Person pointer. */
void Registration::listPeople() const
{
    if (studentCount + instructorCount == 0)
        cout << "No people added yet." << endl;
    for (int i = 0; i < studentCount + instructorCount; i++)
        people[i]->display();
}

/* Show each section and its availability. */
void Registration::listCourses() const
{
    cout << "Sections: " << getCourseCount() << endl;
    for (int i = 0; i < courseCount; i++)
        courses[i]->display();
}
