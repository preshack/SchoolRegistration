/*
    Purpose: Declare a course section and its registration operations.
    Team: Preshak, Shahin, Dhrut
*/
#ifndef COURSE_H
#define COURSE_H

#include <string>
#include "Instructor.h"
#include "Student.h"

class Course
{
private:
    std::string code;
    std::string title;
    int credits;
    int capacity;
    Instructor* instructor;
    Student** roster;
    int count;
    int allocated;

    /* Keep each roster under one course's ownership. */
    Course(const Course& other);
    /* Prevent assignment from sharing the same roster array. */
    Course& operator=(const Course& other);
    /* Return the student's position or -1 if absent. */
    int findStudent(int id) const;
    /* Increase storage without increasing the registration limit. */
    void grow();

public:
    /* Create an empty section taught by an existing instructor. */
    Course(const std::string& code, const std::string& title, int credits,
           int capacity, Instructor& instructor);
    /* Release the roster array. */
    ~Course();
    /* Return the section code. */
    std::string getCode() const;
    /* Show course details and available space. */
    void display() const;
    /* List students and their current grades. */
    void printRoster() const;
    /* Add a student to both the roster and transcript. */
    bool enroll(Student& student);
    /* Remove an ungraded registration. */
    bool drop(int id);
    /* Record or correct an enrolled student's grade. */
    bool recordGrade(int id, char grade);
};

#endif
