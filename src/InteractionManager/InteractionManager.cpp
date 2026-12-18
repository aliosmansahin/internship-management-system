#include "InteractionManager.h"

#include <cassert>
#include <iostream>

std::shared_ptr<InteractionGroup> InteractionManager::MakeInteractionGroup(const std::string &groupName, bool hasBackInteraction)
{
	auto group = std::make_shared<InteractionGroup>();

	group->Reset(hasBackInteraction);

	interactionGroups[groupName] = group;

	return group;
}

void InteractionManager::UseNextGroup(const std::string &groupName)
{
	this->requestedGroup = groupName;
}

void InteractionManager::DoRequestedInteractionGroup()
{
	if (requestedGroup.empty())
		return;

	auto group = interactionGroups.find(requestedGroup);

	if (group == interactionGroups.end())
		return;

	requestedGroup = "";

	assert(group->second->HasInteractions() && "Menu must have interactions to show");

	if (handledRequestFirstTime)
	{
		handledRequestFirstTime = false;
	}
	else
	{
		std::cout << std::endl;
	}

	group->second->ShowInteractions();

	std::cout << std::endl;

	group->second->Interact();
}
