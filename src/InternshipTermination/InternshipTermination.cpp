#include "InternshipTermination.h"

InternshipTermination::InternshipTermination(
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
	int firmScore) : internshipId(id),
					 studentId(studentId),
					 internshipLogbook(internshipLogbook),
					 engineerFile(engineerFile),
					 signatures(signatures),
					 insurance(insurance),
					 actualInternshipDays(actualInternshipDays),
					 projectName(projectName),
					 projectDescription(projectDescription),
					 reportDescription(reportDescription),
					 firmScore(firmScore)
{
}

InternshipTermination::InternshipTermination(FileHandler &handler) :
	internshipId(0),
	studentId(-1),
	internshipLogbook(false),
	engineerFile(false),
	signatures(false),
	insurance(false),
	actualInternshipDays(0),
	projectName(""),
	projectDescription(""),
	reportDescription(""),
	firmScore(-1)
{
	do
	{
		std::string key = handler.ReadNext<std::string>();

		if (handler.IsLastReadLineEmpty())
			break;

		if (key == "basvuruNo")
			internshipId = handler.ReadNext<InternshipId>();
		else if (key == "ogrenciNo")
			studentId = handler.ReadNext<StudentId>();
		else if (key == "stajDefteriTeslim")
			internshipLogbook = handler.ReadNext<bool>();
		else if (key == "muhendisBelgesiTeslim")
			engineerFile = handler.ReadNext<bool>();
		else if (key == "imzalarTam")
			signatures = handler.ReadNext<bool>();
		else if (key == "sigortaUygun")
			insurance = handler.ReadNext<bool>();
		else if (key == "fiiliStajGunu")
			actualInternshipDays = handler.ReadNext<unsigned int>();
		else if (key == "projeAdi")
			projectName = handler.ReadNext<std::string>();
		else if (key == "projeAciklamasi")
			projectDescription = handler.ReadNext<std::string>();
		else if (key == "raporAciklamasi")
			reportDescription = handler.ReadNext<std::string>();
		else if (key == "isYeriPuani")
			firmScore = handler.ReadNext<int>();

	} while (!handler.IsLastReadLineEmpty() && !handler.IsEndOfFile());
}
