#pragma once

#include <vector>
#include <memory>

#include "Interaction.h"

#include <iostream>

class InteractionManager
{
public:
	InteractionManager();
	InteractionManager(bool hasPrev);

public:
	void Init();
	void AddInteraction(const std::string &text, const std::function<void()> callback);
	void Close();

public:
	void Interact();
	void ShowInteractions();

public:
	bool HasInteractions() { return !interactions.empty(); }

private:
	std::vector<std::shared_ptr<Interaction>> interactions;
};
