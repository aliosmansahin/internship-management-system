#include "InteractionManager.h"

#include "MenuManager.h"

InteractionManager::InteractionManager()
{
	AddInteraction("Cikis", []() {});
}

InteractionManager::InteractionManager(bool hasPrev)
{
	if (hasPrev)
	{
		AddInteraction("Geri", []()
					   { MenuManager::GetInstance().BackMenu(); });
	}
	else
	{
		AddInteraction("Cikis", []() {});
	}
}

void InteractionManager::Interact()
{
	std::cout << "Seciminiz: ";

	int input; // TODO: Add string check

	std::cin >> input;

	if (input < 0 || input >= interactions.size())
	{
		std::cout << "Seciminiz yukaridakilerden birisi olmalidir." << std::endl;
		Interact(); // Recursively call this function
	}
	else
	{
		interactions[input]->Execute(); // Call indexed interaction callback
	}
}

void InteractionManager::ShowInteractions()
{
	for (int i = 1; i < interactions.size(); ++i)
	{
		std::cout << i << ". "; // Adding index number

		interactions[i]->Show();
	}

	// For back or exit
	{
		std::cout << 0 << ". "; // Adding index number

		interactions[0]->Show();
	}
}

void InteractionManager::AddInteraction(const std::string &text, const std::function<void()> callback)
{
	std::shared_ptr<Interaction> interaction = std::make_shared<Interaction>(text, callback);

	interactions.push_back(interaction);
}
