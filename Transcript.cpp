/*
    Manage course entries and calculate a credit-weighted GPA.
    Team: Preshak, Shahin, Dhrut
*/
#include "Transcript.h"
#include <iostream>
#include <iomanip>
using namespace std;

/* No courses have been added yet. */
Transcript::Transcript()
{
    count = 0;
}

/* The arrays are part of the object and need no delete. */
Transcript::~Transcript()
{
}

/* Search only the occupied positions. */
int Transcript::findCourse(const string& code) const
{
    for (int i = 0; i < count; i++)
    {
        if (codes[i] == code)
            return i;
    }
    return -1;
}

/* An F earns zero points but still counts toward graded credits. */
int Transcript::gradePoints(char grade) const
{
    switch (grade)
    {
        case 'A': return 4;
        case 'B': return 3;
        case 'C': return 2;
        case 'D': return 1;
        case 'F': return 0;
        default: return -1;
    }
}

/* Check space, credits and duplicate codes before adding an entry. */
bool Transcript::addCourse(const string& code, int courseCredits)
{
    if (count == MAX_COURSES || courseCredits < 1 || courseCredits > 6)
        return false;
    if (code.empty() || findCourse(code) != -1)
        return false;

    codes[count] = code;
    credits[count] = courseCredits;
    grades[count] = '-';
    count++;
    return true;
}

/* Shift all three arrays together so each grade stays with its course. */
bool Transcript::dropCourse(const string& code)
{
    int position = findCourse(code);
    if (position == -1 || grades[position] != '-')
        return false;

    for (int i = position; i < count - 1; i++)
    {
        codes[i] = codes[i + 1];
        credits[i] = credits[i + 1];
        grades[i] = grades[i + 1];
    }
    count--;
    return true;
}

/* Replace the grade in place so a correction never adds extra credits. */
bool Transcript::setGrade(const string& code, char grade)
{
    int position = findCourse(code);
    if (position == -1 || gradePoints(grade) == -1)
        return false;

    grades[position] = grade;
    return true;
}

/* Distinguish a missing course from a course awaiting a grade. */
char Transcript::getGrade(const string& code) const
{
    int position = findCourse(code);
    if (position == -1)
        return '?';
    return grades[position];
}

/* Divide total quality points by the number of graded credits. */
double Transcript::getGPA() const
{
    double totalPoints = 0.0;
    int gradedCredits = 0;

    for (int i = 0; i < count; i++)
    {
        if (grades[i] != '-')
        {
            totalPoints += gradePoints(grades[i]) * credits[i];
            gradedCredits += credits[i];
        }
    }
    if (gradedCredits == 0)
        return 0.0;
    return totalPoints / gradedCredits;
}

/* Show N/A until a grade is recorded, even if the student has courses. */
void Transcript::display() const
{
    bool hasGrade = false;
    if (count == 0)
        cout << "No courses on this transcript." << endl;

    for (int i = 0; i < count; i++)
    {
        cout << codes[i] << "  Credits: " << credits[i]
             << "  Grade: " << grades[i] << endl;
        if (grades[i] != '-')
            hasGrade = true;
    }

    if (hasGrade)
        cout << "GPA: " << fixed << setprecision(2) << getGPA() << endl;
    else
        cout << "GPA: N/A" << endl;
}
