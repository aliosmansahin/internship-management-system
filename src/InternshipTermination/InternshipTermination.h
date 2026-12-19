#pragma once

#include <string>

#include "Types.h"

#include "FileHandler.h"

#include "InternshipTerminationData.h"

class InternshipTermination
{
private:
	InternshipTermination() = delete;
	InternshipTermination(
		InternshipId id,
		StudentId studentId,
		bool internshipLogbook,
		bool engineerFile,
		bool signatures,
		bool insurance,
		unsigned int actualInternshipDays,
		const std::string &projectName,
		const std::string &projectDescription,
		const std::string &reportDescription,
		int firmScore);
	InternshipTermination(FileHandler &handler);

private:
	void SaveDataToFile(FileHandler& handler) const;

private:
	InternshipTerminationData GetData() const
	{
		return InternshipTerminationData{internshipId, studentId, internshipLogbook, engineerFile, signatures,
										 insurance, actualInternshipDays, projectName, projectDescription,
										 reportDescription, firmScore};
	}

public:
	InternshipId GetInternshipId() const { return internshipId; }

	friend class InternshipManager;

private:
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
	int firmScore;
};