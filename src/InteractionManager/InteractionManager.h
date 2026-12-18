#pragma once

#include "InteractionGroup.h"

#include <memory>
#include <unordered_map>

class InteractionManager
{
public:
	InteractionManager()
	{
		requestedGroup = "";
		handledRequestFirstTime = true;
	};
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
