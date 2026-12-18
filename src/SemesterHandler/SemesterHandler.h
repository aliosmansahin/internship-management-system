#pragma once

#include <vector>

#include "Date.h"

/* A basic semester object */
struct Semester
{
	Date start;
	Date end;
};

/*
	This class stores the semester data and provides some checker methods

	While we are creating internship application,
	we have to warn the user if the internship days are in the semester.

	It lazy loads the semester data
	It it suitable with static
*/
class SemesterHandler
{
public:
	static bool CheckIfDatesInSemester(const Date &start, const Date &end);

	static bool LoadSemesters();

private:
	static std::vector<Semester> semesters;
};