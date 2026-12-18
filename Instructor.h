/*
    Instructor.h - Declare the instructor role and its department.
    Team: Preshak, Shahin, Dhrut
*/
#ifndef INSTRUCTOR_H
#define INSTRUCTOR_H

#include "Person.h"

class Instructor : public Person
{
private:
    std::string department;

public:
    /* Create an instructor with a name and department. */
    Instructor(const std::string& newName, const std::string& newDepartment);

    /* Clean up the instructor record. */
    ~Instructor() override;

    /* Read the current department. */
    std::string getDepartment() const;

    /* Reject a blank department. */
    void setDepartment(const std::string& newDepartment);

    /* Show the instructor's name, ID and department. */
    void display() const override;
};

#endif
