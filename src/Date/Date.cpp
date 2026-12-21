#include "Date.h"

#include <chrono>
#include <time.h>
#include <stdexcept>
#include <cstdlib>

#include "Util.h"

Date::Date()
{
    auto now = std::chrono::system_clock::now();
    time_t nowTime = std::chrono::system_clock::to_time_t(now);

    tm *localTime = std::localtime(&nowTime); // No need to get utc time

    this->day = localTime->tm_mday;
    this->month = localTime->tm_mon + 1;
    this->year = localTime->tm_year + 1900;

    this->totalDays = CalculateTotalDays();
}

Date::Date(int day, int month, int year)
{
    this->day = day;
    this->month = month;
    this->year = year;

    CheckDateCorrectness();

    this->totalDays = CalculateTotalDays();
}

Date::Date(const std::string &dd_mm_yyyy)
{
    std::string ddmmyyyy = dd_mm_yyyy; 
    
    ddmmyyyy.erase(
        std::remove_if(ddmmyyyy.begin(), ddmmyyyy.end(), [](unsigned char c) { return Util::IsSpaceAscii(c); }),
        ddmmyyyy.end());

    std::string dayStr = "";
    std::string monthStr = "";
    std::string yearStr = "";

    int formatMode = 0; // 0 - day, 1 - month, 2 - year

    for (int i = 0; i < ddmmyyyy.size(); ++i)
    {
        char currentChar = ddmmyyyy[i];

        if (currentChar == '.' || currentChar == '/')
        {
            formatMode++;
            if (formatMode == 3)
                throw std::invalid_argument("not dd./mm./yyyy format");

            continue;
        }

        /* Must only have digits */
        if (!Util::IsDigit(currentChar))
            throw std::invalid_argument("must only have digits");

        switch (formatMode)
        {
        case 0:
            dayStr += currentChar;
            break;
        case 1:
            monthStr += currentChar;
            break;
        case 2:
            yearStr += currentChar;
            break;
        }
    }

    this->day = std::stoi(dayStr);
    this->month = std::stoi(monthStr);
    this->year = std::stoi(yearStr);

    CheckDateCorrectness();

    this->totalDays = CalculateTotalDays();
}

std::string Date::GetDateFormatted(const char &separator) const
{
    std::ostringstream oss;

    std::string dayStr = day < 10 ? "0" : "";
    std::string monthStr = month < 10 ? "0" : "";
    std::string yearStr = "";

    dayStr += std::to_string(day);
    monthStr += std::to_string(month);
    yearStr += std::to_string(year);

    oss << dayStr << separator << monthStr << separator << yearStr;

    return oss.str();
}

int Date::GetDay() const
{
    return day;
}

int Date::GetMonth() const
{
    return month;
}

int Date::GetYear() const
{
    return year;
}

int Date::GetTotalAsDay() const
{
    return totalDays;
}

bool Date::IsBeforeOf(const Date &other) const
{
    return totalDays < other.totalDays;
}

bool Date::IsSameAs(const Date &other) const
{
    return totalDays == other.totalDays;
}

bool Date::IsAfterOf(const Date &other) const
{
    return totalDays > other.totalDays;
}

bool Date::IsBeforeOrSameAs(const Date &other) const
{
    return IsBeforeOf(other) || IsSameAs(other);
}

bool Date::IsAfterOrSameAs(const Date &other) const
{
    return IsAfterOf(other) || IsSameAs(other);
}

bool Date::operator<(const Date &other) const
{
    return IsBeforeOf(other);
}

bool Date::operator==(const Date &other) const
{
    return IsSameAs(other);
}

bool Date::operator>(const Date &other) const
{
    return IsAfterOf(other);
}

bool Date::operator<=(const Date &other) const
{
    return IsBeforeOrSameAs(other);
}

bool Date::operator>=(const Date &other) const
{
    return IsAfterOrSameAs(other);
}

int Date::GetDayDifferenceBetween(const Date &other) const
{
    return abs(totalDays - other.totalDays);
}

/*
    Friday = 6
    Saturday = 0
    Sunday = 1 ...
*/
int Date::GetWeekday() const
{
    /* Zeller's Congruence */

    int q = day;
    int m = month;
    int y = year;

    if (m == 1 || m == 2)
    {
        m += 12;
        y -= 1;
    }

    int K = y % 100;
    int J = y / 100;

    int h = (q + (13 * (m + 1) / 5) + K + (K / 4) + (J / 4) + 5 * J) % 7;

    return h;
}

void Date::ForEach(const Date &start, const Date &end, std::function<void(const Date &)> callback)
{
    if (end < start)
        return;

    int currentYear = start.GetYear();
    int currentMonth = start.GetMonth();
    int currentDay = start.GetDay();

    Date current(currentDay, currentMonth, currentYear);

    while (current <= end)
    {
        callback(current);

        int months[] = {0, 31, current.IsLeapYear() ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

        currentDay++;

        if (months[currentMonth] < currentDay)
        {
            currentDay = 1;
            currentMonth++;

            if (currentMonth > 12)
            {
                currentMonth = 1;
                currentYear++;
            }
        }

        current = Date(currentDay, currentMonth, currentYear);
    }
}

int Date::CalculateTotalDays() const
{
    int months[] = {0, 31, IsLeapYear() ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    /* Calculate from years */
    int yearsToCalc = year - 1; // Remove current year
    int leapYearCount = (yearsToCalc / 4) - (yearsToCalc / 100) + (yearsToCalc / 400);
    int total = 365 * yearsToCalc + leapYearCount;

    /* Calculate from months */
    for (int i = 1; i < month; ++i)
    {
        total += months[i];
    }

    /* Calculate from days */
    total += day;

    return total;
}

void Date::CheckDateCorrectness() const
{
    if (year <= 0)
        throw std::invalid_argument("geçersiz tarih");
    if (month <= 0 || month >= 13)
        throw std::invalid_argument("geçersiz tarih");

    int months[] = {0, 31, IsLeapYear() ? 29 : 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};

    if (day <= 0 || day > months[month])
        throw std::invalid_argument("geçersiz tarih");
}

bool Date::IsLeapYear() const
{
    bool check4 = year % 4 == 0;
    bool check100 = year % 100 == 0;
    bool check400 = year % 400 == 0;

    return check4 && (!check100 || (check400));
}
