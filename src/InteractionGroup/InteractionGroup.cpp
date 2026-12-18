#include "InteractionGroup.h"

#include <sstream>

#include "MenuManager.h"

void InteractionGroup::Interact()
{
    int input;

    do
    {
        std::cout << "Seciminiz: ";

        std::string line;
        std::getline(std::cin, line);

        std::istringstream iss(line);

        if (!(iss >> input))
        {
            std::cin.clear();

            if (line == "teapot")
            {
                std::cout
                    << "             ;,'\n"
                    << "     _o_    ;:;'\n"
                    << " ,-.'---`.__ ;\n"
                    << "((j`=====',-'\n"
                    << " `-\\     /\n"
                    << "    `-=-'\n"
                    << "Error 418: I'm a teapot.\n";
            }
            else
            {
                std::cout << "Lutfen sayi secin!" << "\n";
            }
            continue;
        }

        std::cin.clear();

        if (input < 0 || input >= interactions.size())
        {
            std::cout << "Seciminiz yukaridakilerden birisi olmalidir." << std::endl;
            continue; // Get input again
        }
        else
        {
            interactions[input]->Execute(); // Call indexed interaction callback
            break;                          // End input getting
        }
    } while (true);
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

void InteractionGroup::Reset(bool hasBackInteraction)
{
    interactions.clear();

    if (!hasBackInteraction)
        return;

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
