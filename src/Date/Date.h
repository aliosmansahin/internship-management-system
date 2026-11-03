#pragma once

#include <string>
#include <sstream>

class Date
{
public:
    Date() = delete; // TODO: Consider using this constructor for storing now
    Date(int day, int month, int year);
    Date(const std::string &dd_mm_yyyy);

public:
    std::string GetDateFormatted(const char &separator = '.') const;
    int GetDay() const;
    int GetMonth() const;
    int GetYear() const;
    int GetTotalAsDay() const;

public:
    bool IsBeforeOf(const Date &other) const;
    bool IsSameAs(const Date &other) const;
    bool IsAfterOf(const Date &other) const;
    bool IsBeforeOrSameAs(const Date &other) const;
    bool IsAfterOrSameAs(const Date &other) const;

public:
    bool operator<(const Date &other) const;
    bool operator==(const Date &other) const;
    bool operator>(const Date &other) const;
    bool operator<=(const Date &other) const;
    bool operator>=(const Date &other) const;

public:
    int GetDayDifferenceBetween(const Date &other) const;

private:
    bool IsLeapYear() const;

private:
    int CalculateTotalDays() const;
    void CheckDateCorrectness() const;

private:
    int day;
    int month;
    int year;

    int totalDays;
};