/*
    Student.cpp - Store and display student information.
    Team: Preshak, Shahin, Dhrut
*/
#include "Student.h"
#include <iostream>
using namespace std;

/* Let Person assign the ID and store the name. */
Student::Student(const string& newName, const string& newMajor) : Person(newName)
{
    major = "Undeclared";
    setMajor(newMajor);
}

/* Member objects are destroyed automatically. */
Student::~Student()
{
}

/* Return the current major. */
string Student::getMajor() const
{
    return major;
}

/* Keep the existing major when the input is blank. */
void Student::setMajor(const string& newMajor)
{
    if (hasText(newMajor))
    {
        major = newMajor;
    }
}

/* Update grades without making a copy of the transcript. */
Transcript& Student::getTranscript()
{
    return transcript;
}

/* Read the transcript when displaying a student's grades. */
const Transcript& Student::getTranscript() const
{
    return transcript;
}

/* Print one line for the people list. */
void Student::display() const
{
    cout << "Student " << getID() << " | " << getName()
         << " | Major: " << major << endl;
}
