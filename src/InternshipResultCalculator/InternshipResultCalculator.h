#pragma once

struct InternshipCalculationResult
{
    unsigned int acceptedDays;
    double totalScore;
};

/*
    This logic is separated from InternshipManager for a better readability
*/
class InternshipResultCalculator
{
public:
    static InternshipCalculationResult CalculateInternshipResultFromScoresAndDays(double projectScore,
                                                                                  double designScore,
                                                                                  double presentationScore,
                                                                                  double contentScore,
                                                                                  double interviewScore,
                                                                                  double firmScore,
                                                                                  unsigned int actualInternshipDays,
                                                                                  unsigned int requestedInternshipDays,
                                                                                  unsigned int calculatedInternshipDays) noexcept;
};