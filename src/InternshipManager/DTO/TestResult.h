#pragma once

#include <vector>

enum class InternshipManagerErrorCodes;

struct TestResult {
	std::vector<InternshipManagerErrorCodes> errors;
	// TODO: Consider adding warnings
};