/*
    Store a student's courses, credits and grades.
    Team: Preshak, Shahin, Dhrut
*/
#ifndef TRANSCRIPT_H
#define TRANSCRIPT_H

#include <string>

class Transcript
{
private:
    static const int MAX_COURSES = 30;
    std::string codes[MAX_COURSES];
    int credits[MAX_COURSES];
    char grades[MAX_COURSES];
    int count;

    /* Find the position of a course or return -1. */
    int findCourse(const std::string& code) const;

    /* Convert a letter grade to points or return -1 for an invalid grade. */
    int gradePoints(char grade) const;

public:
    /* Start with an empty transcript. */
    Transcript();

    /* Release the transcript when the student is destroyed. */
    ~Transcript();

    /* Add a course without a grade. */
    bool addCourse(const std::string& code, int courseCredits);

    /* Remove a course only if it has no recorded grade. */
    bool dropCourse(const std::string& code);

    /* Record or correct a letter grade. */
    bool setGrade(const std::string& code, char grade);

    /* Return '-' for an ungraded course and '?' for a missing course. */
    char getGrade(const std::string& code) const;

    /* Calculate the GPA using only graded credits. */
    double getGPA() const;

    /* Print the course list and GPA. */
    void display() const;
};

#endif
