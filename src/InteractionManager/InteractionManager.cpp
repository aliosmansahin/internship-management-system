#include "InteractionManager.h"

void InteractionManager::Interact()
{
	std::cout << "Seciminiz: ";

	int input; //TODO: Add string check

	std::cin >> input;

	if (input < 0 || input >= interactions.size()) {
		std::cout << "Seciminiz yukaridakilerden birisi olmalidir." << std::endl;
		Interact(); //Recursively call this function
	}
	else {
		interactions[input]->Execute(); //Call indexed interaction callback
	}
}

void InteractionManager::ShowInteractions()
{
	for (int i = 0; i < interactions.size(); ++i) {
		std::cout << i << ". "; //Adding index number

		interactions[i]->Show();
	}
}

void InteractionManager::AddInteraction(const std::string& text, const std::function<void()> callback)
{
	std::shared_ptr<Interaction> interaction = std::make_shared<Interaction>(text, callback);

	interactions.push_back(interaction);
}

