#pragma once

#include "User.h"

class Student : public User
{
public:
    Student() = delete;
    Student(std::string firstName, std::string lastName, std::string major, int studentId, int semesterCount);
    ~Student() = default;

public:
    int GetStudentId() { return studentId; }

private:
    std::string major;
    int studentId;
    int semesterCount;
};
