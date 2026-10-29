#pragma once

#include <vector>
#include <memory>

#include "Interaction.h"

#include <iostream>

class InteractionManager
{
public:
	InteractionManager() = default;
	~InteractionManager() = default;

	void AddInteraction(const std::string &text, const std::function<void()> callback);
	void Reset(bool hasPrev); //Clears and pushes back - exit interactions

public:
	void Interact();
	void ShowInteractions();

public:
	bool HasInteractions() { return !interactions.empty(); }

private:
	std::vector<std::shared_ptr<Interaction>> interactions;
};
