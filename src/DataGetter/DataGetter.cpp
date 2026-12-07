#include "DataGetter.h"

#include "SessionManager.h"
#include "FileHandler.h"

std::unordered_map<int, StudentData> DataGetter::idToStudentMap = {};

StudentData DataGetter::GetStudentFromId(int studentId)
{
	/* This method can only be called with a commission member session */
	if (!SessionManager::GetInstance().HasLoggedInAsCommissionMember() || !SessionManager::GetInstance().GetLoggedInCommissionMember())
		return {};

	/* Student data does never change, so we can only load the data */

	auto studentIter = idToStudentMap.find(studentId);
	if (studentIter != idToStudentMap.end())
		return studentIter->second;

	FileHandler handler("test_data/ogrenciler.txt", ";;;;", FileHandlerMode::READ);

	if (!handler.IsOpen())
		return {};

	while (!handler.IsEndOfFile())
	{
		if (handler.ReadNext<int>() == studentId)
		{
			std::string firstName = handler.ReadNext<std::string>();
			std::string lastName = handler.ReadNext<std::string>();

			StudentData data{firstName, lastName, studentId};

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
