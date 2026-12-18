/*
    Purpose: Keep the people and course sections for one session.
    Authors: Preshak, Shahin, Dhrut
*/
#ifndef REGISTRATION_H
#define REGISTRATION_H

#include "Student.h"
#include "Instructor.h"
#include "Course.h"

class Registration
{
private:
    Student* students[100];
    Instructor* instructors[30];
    Person* people[130];
    Course* courses[30];
    int studentCount;
    int instructorCount;
    int courseCount;

    /* Prevent two registries from owning the same objects. */
    Registration(const Registration& other);
    /* Prevent ownership from being copied by assignment. */
    Registration& operator=(const Registration& other);

public:
    /* Start an empty registry. */
    Registration();
    /* Release courses before the people they reference. */
    ~Registration();
    /* Return the number of sections. */
    int getCourseCount() const;
    /* Add a student and print the new ID. */
    void addStudent(const std::string& name, const std::string& major);
    /* Add an instructor and print the new ID. */
    void addInstructor(const std::string& name, const std::string& department);
    /* Create a section if the instructor and section code are valid. */
    /* Section codes must already be uppercase (main.cpp does this). */
    void addCourse(const std::string& code, const std::string& title,
                   int credits, int capacity, int instructorID);
    /* Look up a student by ID. */
    Student* findStudent(int id) const;
    /* Look up a section by its uppercase code. */
    Course* findCourse(const std::string& code) const;
    /* Show all students and instructors through Person pointers. */
    void listPeople() const;
    /* Show the current sections. */
    void listCourses() const;
};
#endif
