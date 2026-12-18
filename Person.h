/*
    Person.h - Common information for students and instructors.
    Team: Preshak, Shahin, Dhrut
*/
#ifndef PERSON_H
#define PERSON_H

#include <string>

class Person
{
private:
    std::string name;
    int id;
    static int nextID;

protected:
    /* Check for a nonblank character in a name, major or department. */
    static bool hasText(const std::string& text);

public:
    /* Assign the next available ID. */
    Person(const std::string& newName);

    /* Allow deletion through a Person pointer. */
    virtual ~Person();

    /* Check the next available ID without using it. */
    static int getNextID();

    /* Return this person's ID. */
    int getID() const;

    /* Return the person's full name. */
    std::string getName() const;

    /* Keep the old name if the new one is blank. */
    void setName(const std::string& newName);

    /* Let each role print its own information. */
    virtual void display() const = 0;
};

#endif
