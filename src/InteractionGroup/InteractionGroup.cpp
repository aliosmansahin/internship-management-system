#include <limits>

#include "InteractionGroup.h"

#include "MenuManager.h"

void InteractionGroup::Interact()
{
    std::cout << "Seciminiz: ";

    int input; // TODO: Add string check

    std::cin >> input;

    std::cin.clear();

    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // To prevent next getlines instantly take \n as input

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

void InteractionGroup::ShowInteractions() const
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

void InteractionGroup::AddInteraction(const std::string &text, const std::function<void()> callback)
{
    std::shared_ptr<Interaction> interaction = std::make_shared<Interaction>(text, callback);

    interactions.push_back(interaction);
}

void InteractionGroup::Reset()
{
    interactions.clear();

    if (MenuManager::GetInstance().HasPreviousMenu())
    {
        AddInteraction("Geri", []()
                       { MenuManager::GetInstance().BackMenu(); });
    }
    else
    {
        AddInteraction("Cikis", []() {});
    }
}
