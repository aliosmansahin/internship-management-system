#pragma once

#include <vector>

#include "TestCodes.h"

struct TestResult
{
	std::vector<InternshipManagerErrorCodes> errors;
	std::vector<InternshipManagerWarningCodes> warnings;
};