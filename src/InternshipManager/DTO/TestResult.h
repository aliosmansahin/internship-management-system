#pragma once

#include <vector>

enum class InternshipManagerErrorCodes;
enum class InternshipManagerWarningCodes;

struct TestResult {
	std::vector<InternshipManagerErrorCodes> errors;
	std::vector<InternshipManagerWarningCodes> warnings;
};