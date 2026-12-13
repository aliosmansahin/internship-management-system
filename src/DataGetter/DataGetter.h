#pragma once

#include <unordered_map>

#include "DTO.h"

#include "Types.h"

/*
	This class holds some methods to get data from the database files. (in this project: .txt files)

	For instance: getting the student name from id

	Because the methods are public, we need to check for which data will be able to accessible with current session
	(A student won't be able to get each students name for itself, etc...)

	This is a static class, so no need to instantiate it,
	actually might be Singleton but it usually will use functions mostly.
	So no need it.

	It will return its DTOs (which are in the DTO.h file of the current path)
	DTOs are included in this file
*/

class DataGetter
{
public:
	/* Disable instantiating */
	DataGetter() = delete;
	~DataGetter() = delete;

	static StudentData GetStudentFromId(StudentId studentId);

private:
	static std::unordered_map<StudentId, StudentData> idToStudentMap; // This will work as like a basic cache
};