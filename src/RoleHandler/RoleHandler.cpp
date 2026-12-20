#include "RoleHandler.h"

#include "DataGetter.h"

bool RoleHandler::IsQualified(StudentId studentId, std::string_view role)
{
	StudentData data = DataGetter::GetStudentFromId(studentId);

	if (data.studentId == -1)
		return false;

	const RoleList* roleList = GetRoleListOfMajor(data.major);

	if (!roleList)
		return false;

	return roleList->Contains(role);
}

const RoleList* RoleHandler::GetRoleListOfMajor(std::string_view major)
{
	for (const auto& [byMajor, roles] : QualificationRoles::rolesByMajor) {
		if (QualificationRoles::Helper::DeepCompare(major, byMajor))
			return &roles;
	}

	return nullptr;
}
