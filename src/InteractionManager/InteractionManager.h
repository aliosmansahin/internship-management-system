#pragma once

#include "InteractionGroup.h"

#include <memory>
#include <iostream>
#include <unordered_map>
#include <cassert>

class InteractionManager
{
public:
	InteractionManager() { requestedGroup = ""; };
	~InteractionManager() = default;

public:
	std::shared_ptr<InteractionGroup> MakeInteractionGroup(const std::string &groupName, bool hasBackInteraction = true);
	void UseNextGroup(const std::string &groupName);
	void DoRequestedInteractionGroup();

	void Reset()
	{
		interactionGroups.clear();
		handledRequestFirstTime = true;
	}

public:
	bool HasRequestedGroup() const { return !requestedGroup.empty(); }

private:
	std::unordered_map<std::string, std::shared_ptr<InteractionGroup>> interactionGroups;

	std::string requestedGroup;

	bool handledRequestFirstTime;
};
