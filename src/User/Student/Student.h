#pragma once

#include "User.h"

#include "Types.h"

class Student : public User
{
public:
    Student() = delete;
    Student(std::string firstName, std::string lastName, std::string major, StudentId studentId, int semesterCount);
    ~Student() = default;

public:
    StudentId GetStudentId() const { return studentId; }
    int GetSemesterCount() const { return semesterCount; }
    std::string GetMajor() const { return major; }

private:
    std::string major;
    StudentId studentId;
    int semesterCount;
};
