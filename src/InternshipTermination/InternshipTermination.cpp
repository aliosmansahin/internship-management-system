#include "InternshipTermination.h"

InternshipTermination::InternshipTermination(
	InternshipId id,
	StudentId studentId,
	bool internshipLogbook,
	bool engineerFile,
	bool signatures,
	bool insurance,
	unsigned int actualInternshipDays,
	const std::string& projectName,
	const std::string& projectDescription,
	const std::string& reportDescription,
	int firmPoints) : internshipId(id),
					  studentId(studentId),
					  internshipLogbook(internshipLogbook),
					  engineerFile(engineerFile),
					  signatures(signatures),
					  insurance(insurance),
					  actualInternshipDays(actualInternshipDays),
					  projectName(projectName),
					  projectDescription(projectDescription),
					  reportDescription(reportDescription),
					  firmPoints(firmPoints)
{}

InternshipTermination::InternshipTermination(FileHandler & handler)
{
	/* TODO: Impl from file */
}
