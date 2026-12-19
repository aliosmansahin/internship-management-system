#include "DataGetter.h"

#include "SessionManager.h"
#include "FileHandler.h"

#include "FilePath.h"

std::unordered_map<StudentId, StudentData> DataGetter::idToStudentMap = {};

StudentData DataGetter::GetStudentFromId(StudentId studentId)
{
	/* This method can only be called with a commission member session, or a student session that is calling its own student data */
	bool isCommissionMember = SessionManager::GetInstance().HasLoggedInAsCommissionMember() && SessionManager::GetInstance().GetLoggedInCommissionMember();
	bool studentAllowed = false;
	if (SessionManager::GetInstance().HasLoggedInAsStudent())
	{
		const Student *student = SessionManager::GetInstance().GetLoggedInStudent();

		if (student)
		{
			studentAllowed = (studentId == student->GetStudentId());
		}
	}

	if (!isCommissionMember && !studentAllowed)
		return {};

	/* Student data does never change, so we can only load the data */

	auto studentIter = idToStudentMap.find(studentId);
	if (studentIter != idToStudentMap.end())
		return studentIter->second;

	FileHandler handler(STUDENTS_LOAD_PATH, ";;;;", FileHandlerMode::READ);

	if (!handler.IsOpen())
		return {};

	while (!handler.IsEndOfFile() && !handler.IsNextReadLineEmpty())
	{
		if (handler.ReadNext<StudentId>() == studentId)
		{
			std::string firstName = handler.ReadNext<std::string>();
			std::string lastName = handler.ReadNext<std::string>();
			std::string major = handler.ReadNext<std::string>();
			int semesterCount = handler.ReadNext<int>();

			StudentData data{firstName, lastName, major, semesterCount, studentId};

			idToStudentMap.insert({studentId, data});

			return data;
		}
		else
		{
			handler.MoveToNextLine();
		}
	}

	return {};
}
