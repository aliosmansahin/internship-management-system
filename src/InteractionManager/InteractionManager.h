#pragma once

#include <vector>
#include <memory>

#include "Interaction.h"

#include <iostream>

class InteractionManager {
public:
	void AddInteraction(const std::string& text, const std::function<void()> callback);

public:
	void Interact();
	void ShowInteractions();

private:
	std::vector<std::shared_ptr<Interaction>> interactions;
};
