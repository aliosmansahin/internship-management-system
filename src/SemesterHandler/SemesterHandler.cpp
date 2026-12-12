#include "SemesterHandler.h"

#include "FileHandler.h"

std::vector<Semester> SemesterHandler::semesters = {};

bool SemesterHandler::CheckIfDatesInSemester(const Date& start, const Date& end)
{
	/* Its supposed to lazy load the semesters */
	if (semesters.empty() && !LoadSemesters())
		return false;

	/* Check the semesters */
	/*
		is -> internship start
		ie -> internship end
		ss -> semester start
		se -> semester end
	*/
	/*
	#### Timeline visualization ####

	1) Return true
	     is  ss   ie        se
	  ---------------------------

	2) Return true
		 ss    is   ie  se
	  ---------------------------

	3) Return true
		 ss    is       se ie
	  ---------------------------

	4) Return false
		 ss      se  is  ie
	  ---------------------------

	Intersnip dates are not overlapping over the semester dates
	*/
	for (const auto& semester : semesters) {
		bool isInSemester = start.IsBeforeOrSameAs(semester.end) && end.IsAfterOrSameAs(semester.start);

		if (isInSemester)
			return true;
	}

	return false;
}

bool SemesterHandler::LoadSemesters()
{
	FileHandler handler("test_data/donemler.txt", ";", FileHandlerMode::READ);

	if (!handler.IsOpen())
		return false;

	while (!handler.IsEndOfFile())
	{
		/* startDate;endDate */
		Date startDate = handler.ReadNext<Date>();
		Date endDate = handler.ReadNext<Date>();

		// It is safe to check empty end lines
		if (handler.IsEndOfFile())
			break;

		semesters.push_back({ startDate, endDate });
	}

	return true;
}
