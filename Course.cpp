/*
    Purpose: Manage seats, enrollment and grades for one course.
    Team: Preshak, Shahin, Dhrut
*/
#include "Course.h"
#include <iostream>
using namespace std;

/* Start with one seat in memory and grow as students enroll. */
Course::Course(const string& courseCode, const string& courseTitle,
               int courseCredits, int seatLimit, Instructor& teacher)
{
    code = courseCode;
    title = courseTitle;
    credits = courseCredits;
    capacity = seatLimit;
    if (credits < 1 || credits > 6)
    {
        credits = 1;
    }
    if (capacity < 1 || capacity > 100)
    {
        capacity = 1;
    }
    instructor = &teacher;
    count = 0;
    allocated = 1;
    roster = new Student*[allocated];
}

/* The application owns the students and instructor. */
Course::~Course()
{
    delete[] roster;
}

/* Provide the code used to look up this section. */
string Course::getCode() const
{
    return code;
}

/* Search only the occupied seats. */
int Course::findStudent(int id) const
{
    for (int i = 0; i < count; i++)
    {
        if (roster[i]->getID() == id)
        {
            return i;
        }
    }
    return -1;
}

/* Copy the pointers to a larger array and release the old one. */
void Course::grow()
{
    int newSize = allocated * 2;
    if (newSize > capacity)
    {
        newSize = capacity;
    }

    Student** larger = new Student*[newSize];
    for (int i = 0; i < count; i++)
    {
        larger[i] = roster[i];
    }
    delete[] roster;
    roster = larger;
    allocated = newSize;
}

/* Print the course, instructor and seat count. */
void Course::display() const
{
    cout << code << " - " << title << " | Credits: " << credits
         << " | Instructor: " << instructor->getName()
         << " | Enrolled: " << count << "/" << capacity << endl;
}

/* Read grades directly from transcripts so each grade is stored once. */
void Course::printRoster() const
{
    display();
    if (count == 0)
    {
        cout << "No students enrolled." << endl;
        return;
    }

    cout << "ID | Student | Grade" << endl;
    for (int i = 0; i < count; i++)
    {
        cout << roster[i]->getID() << " | " << roster[i]->getName()
             << " | " << roster[i]->getTranscript().getGrade(code) << endl;
    }
}

/* Check the seat limit and transcript before adding a student. */
bool Course::enroll(Student& student)
{
    if (findStudent(student.getID()) != -1)
    {
        cout << "Student is already enrolled." << endl;
        return false;
    }
    if (count == capacity)
    {
        cout << "Course is full." << endl;
        return false;
    }
    if (count == allocated)
    {
        grow();
    }
    if (!student.getTranscript().addCourse(code, credits))
    {
        cout << "Could not add the course to the student's transcript." << endl;
        return false;
    }
    roster[count] = &student;
    count++;
    return true;
}

/* Shift the remaining seats left after a successful transcript change. */
bool Course::drop(int id)
{
    int index = findStudent(id);
    if (index == -1)
    {
        cout << "Student is not enrolled in this course." << endl;
        return false;
    }
    if (!roster[index]->getTranscript().dropCourse(code))
    {
        cout << "Cannot drop a course after a grade has been recorded." << endl;
        return false;
    }
    for (int i = index; i < count - 1; i++)
    {
        roster[i] = roster[i + 1];
    }
    count--;
    roster[count] = 0;
    return true;
}

/* Check enrollment before asking the transcript to validate the grade. */
bool Course::recordGrade(int id, char grade)
{
    int index = findStudent(id);
    if (index == -1)
    {
        cout << "Student is not enrolled in this course." << endl;
        return false;
    }
    if (!roster[index]->getTranscript().setGrade(code, grade))
    {
        cout << "Invalid grade. Use A, B, C, D or F." << endl;
        return false;
    }
    return true;
}
