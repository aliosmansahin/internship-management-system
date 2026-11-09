#pragma once

#include <unordered_set>

#include "Date.h"

class WorkdayCalculator
{
public:
    static int CalculateWorkdayCountBetweenDates(const Date &start, const Date &end, bool saturdayIsHoliday);

    static bool CheckIsHoliday(const Date &date);

    static void LoadHolidays();

private:
    static std::unordered_set<Date> holidays;
};
