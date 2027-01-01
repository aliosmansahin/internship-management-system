#pragma once

#include <string>
#include <sstream>
#include <functional>

class Date
{
public:
    Date(); // Current time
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

    int GetWeekday() const;

public:
    static void ForEach(const Date &start, const Date &end, std::function<void(const Date &)> callback);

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

namespace std
{
    template <>

    struct hash<Date>
    {
        size_t operator()(const Date &d) const
        {
            size_t h1 = std::hash<int>()(d.GetYear());
            size_t h2 = std::hash<int>()(d.GetMonth());
            size_t h3 = std::hash<int>()(d.GetDay());

            return h1 ^ (h2 << 5) ^ (h3 << 9);
        }
    };
}