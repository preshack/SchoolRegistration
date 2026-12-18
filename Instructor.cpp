/*
    Instructor.cpp - Store and display instructor information.
    Team: Preshak, Shahin, Dhrut
*/
#include "Instructor.h"
#include <iostream>
using namespace std;

/* Let Person assign the ID and store the name. */
Instructor::Instructor(const string& newName, const string& newDepartment) : Person(newName)
{
    department = "Unassigned";
    setDepartment(newDepartment);
}

/* Member objects are destroyed automatically. */
Instructor::~Instructor()
{
}

/* Return the current department. */
string Instructor::getDepartment() const
{
    return department;
}

/* Keep the existing department when the input is blank. */
void Instructor::setDepartment(const string& newDepartment)
{
    if (hasText(newDepartment))
    {
        department = newDepartment;
    }
}

/* Print one line for the people list. */
void Instructor::display() const
{
    cout << "Instructor " << getID() << " | " << getName()
         << " | Department: " << department << endl;
}
