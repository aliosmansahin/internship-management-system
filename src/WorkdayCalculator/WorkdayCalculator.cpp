#include "WorkdayCalculator.h"

#include <stdexcept>

#include "FileHandler.h"

std::unordered_set<Date> WorkdayCalculator::holidays = std::unordered_set<Date>();

int WorkdayCalculator::CalculateWorkdayCountBetweenDates(const Date &start, const Date &end, bool saturdayIsHoliday)
{
    if (end < start)
        throw std::invalid_argument("end date can not be before start date");

    int result = 0;

    Date::ForEach(start, end, [&result, &saturdayIsHoliday](const Date &currentChecking)
                  {

                      if (CheckIsHoliday(currentChecking))
                          return;

                      if (currentChecking.GetWeekday() == 1)
                          return;

                      if (saturdayIsHoliday && currentChecking.GetWeekday() == 0)
                          return;

                      result++; });

    return result;
}

bool WorkdayCalculator::CheckIsHoliday(const Date &date)
{
    /*
        Check if the given date is in the holidays,
        Holiday data is loaded once when this function is called,
        Next calls use the cached data
    */

    if (holidays.empty())
    {
        if (!LoadHolidays())
            return false;
    }

    return holidays.find(date) != holidays.end();
}

bool WorkdayCalculator::LoadHolidays()
{
    FileHandler handler("test_data/resmi_tatiller.txt", "", FileHandlerMode::READ);

    if (!handler.IsOpen())
        return false; // TODO: Throwing exception

    while (!handler.IsEndOfFile() && !handler.IsNextReadLineEmpty())
    {
        Date readDate = handler.ReadNext<Date>();

        holidays.insert(readDate);
    }

    return true;
}
