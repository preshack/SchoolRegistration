/*
    Student.h - Declare the student role and its major.
    Team: Preshak, Shahin, Dhrut
*/
#ifndef STUDENT_H
#define STUDENT_H

#include "Person.h"
#include "Transcript.h"

class Student : public Person
{
private:
    std::string major;
    Transcript transcript;

public:
    /* Create a student with a name and major. */
    Student(const std::string& newName, const std::string& newMajor);

    /* Clean up the student record. */
    ~Student() override;

    /* Read the current major. */
    std::string getMajor() const;

    /* Reject a blank major. */
    void setMajor(const std::string& newMajor);

    /* Allow grade updates on the original transcript. */
    Transcript& getTranscript();

    /* Allow read-only access for reports. */
    const Transcript& getTranscript() const;

    /* Show the student's name, ID and major. */
    void display() const override;
};

#endif
