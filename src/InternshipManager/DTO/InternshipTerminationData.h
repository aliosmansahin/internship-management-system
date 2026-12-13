#pragma once

#include <string>

#include "Types.h"

struct InternshipTerminationData
{
	InternshipId internshipId;
	StudentId studentId;
	bool internshipLogbook;
	bool engineerFile;
	bool signatures;
	bool insurance;
	unsigned int actualInternshipDays;
	std::string projectName;
	std::string projectDescription;
	std::string reportDescription;
	int firmPoints;
};