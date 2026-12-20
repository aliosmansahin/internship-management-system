#pragma once

#include <string_view>

#include "Types.h"

#include "QualificationRules.h"

/*
	This class checks the authorized person title for qualified titles
*/

class RoleHandler 
{
public:
	static bool IsQualified(StudentId studentId, std::string_view role);

private:
	static const RoleList* GetRoleListOfMajor(std::string_view major);
};