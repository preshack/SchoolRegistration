/*
    Person.cpp - Assign IDs and manage names for both roles.
    Team: Preshak, Shahin, Dhrut
*/
#include "Person.h"
using namespace std;

int Person::nextID = 1001;

/* Students and instructors share one sequence of IDs. */
Person::Person(const string& newName)
{
    id = nextID;
    nextID++;
    name = "Unknown";
    setName(newName);
}

/* The name is a string and needs no manual cleanup. */
Person::~Person()
{
}

/* Preview the ID that will be assigned next. */
int Person::getNextID()
{
    return nextID;
}

/* Return the ID assigned at construction. */
int Person::getID() const
{
    return id;
}

/* Return the name, including spaces. */
string Person::getName() const
{
    return name;
}

/* A field made entirely of spaces or tabs is blank. */
bool Person::hasText(const string& text)
{
    for (int i = 0; i < static_cast<int>(text.length()); i++)
    {
        if (text[i] != ' ' && text[i] != '\t' && text[i] != '\r' && text[i] != '\n')
        {
            return true;
        }
    }
    return false;
}

/* Keep the previous name if the new name is blank. */
void Person::setName(const string& newName)
{
    if (hasText(newName))
    {
        name = newName;
    }
}
