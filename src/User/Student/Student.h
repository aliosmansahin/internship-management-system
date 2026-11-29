#pragma once

#include "User.h"

class Student : public User
{
public:
    Student() = delete;
    Student(std::string firstName, std::string lastName, std::string major, int studentId, int semesterCount);
    ~Student() = default;

public:
    int GetStudentId() const { return studentId; }
    int GetSemesterCount() const { return semesterCount; }
    std::string GetMajor() const { return major; }

    /* YES I REMOVED IT */

private:
    std::string major;
    int studentId;
    int semesterCount;
};
