#include "InternshipResult.h"

InternshipResult::InternshipResult(InternshipId internshipId,
                                   StudentId studentId,
                                   const std::string &firstName,
                                   const std::string &lastName,
                                   const std::string &firmName,
                                   unsigned int appliedDays,
                                   unsigned int calculatedDays,
                                   unsigned int actualDays,
                                   unsigned int acceptedDays)
    : internshipId(internshipId),
      studentId(studentId),
      firstName(firstName),
      lastName(lastName),
      firmName(firmName),
      appliedDays(appliedDays),
      calculatedDays(calculatedDays),
      actualDays(actualDays),
      acceptedDays(acceptedDays) {}

InternshipResult::InternshipResult(FileHandler &handler)
{
    /* TODO: Implement this */
}