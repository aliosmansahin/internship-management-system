#include <Student.h>

Student::Student(std::string firstName, std::string lastName, std::string major, StudentId studentId, int semesterCount)
    : User(firstName, lastName)
{
    this->major = major;
    this->studentId = studentId;
    this->semesterCount = semesterCount;
}
