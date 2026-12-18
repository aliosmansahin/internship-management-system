#pragma once

#include <string>

#include "Types.h"

/* DTOs for the data getter */

/* This file is included in the DataGetter.h */

struct StudentData
{
	std::string studentFirstName;
	std::string studentLastName;
	std::string major;
	int semesterCount;
	StudentId studentId = -1; // Student id assignment is the main control check to if data was succeed to get
};