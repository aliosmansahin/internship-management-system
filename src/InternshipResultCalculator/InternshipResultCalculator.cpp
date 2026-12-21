#include "InternshipResultCalculator.h"

InternshipCalculationResult InternshipResultCalculator::CalculateInternshipResultFromScoresAndDays(double projectScore,
                                                                                                   double designScore,
                                                                                                   double presentationScore,
                                                                                                   double contentScore,
                                                                                                   double interviewScore,
                                                                                                   double firmScore,
                                                                                                   unsigned int actualInternshipDays,
                                                                                                   unsigned int requestedInternshipDays,
                                                                                                   unsigned int calculatedInternshipDays) noexcept
{
    double totalScore = 0.15 * projectScore +
                        0.05 * designScore +
                        0.05 * presentationScore +
                        0.15 * contentScore +
                        0.4 * interviewScore +
                        0.2 * firmScore;

    /* Select the minimum one */
    unsigned int minActualAndCalculatedDays = actualInternshipDays < calculatedInternshipDays
                                                  ? actualInternshipDays
                                                  : calculatedInternshipDays;
    unsigned int minInternshipDays = minActualAndCalculatedDays < requestedInternshipDays ? minActualAndCalculatedDays : requestedInternshipDays;

    //Add 1e-9 to fix IEEE-754 floating point arithmetics
    unsigned int acceptedDays = static_cast<unsigned int>((totalScore * minInternshipDays / 100) + 1e-9);

    return {acceptedDays, totalScore};
}