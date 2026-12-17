#include "MenuManager.h"

template <typename T, std::enable_if_t<std::is_base_of_v<IHasPayload, T>, int>>
void MenuManager::NavigateMenu(std::shared_ptr<Payload> payload)
{
    static_assert(std::is_base_of<Menu, T>::value, "T must be derived from Menu");

    if (payload == nullptr)
        throw std::invalid_argument("Payload must be given for this type of Menu");

    nextMenu = std::make_shared<T>();
    dynamic_cast<IHasPayload *>(nextMenu.get())->SetPayload(payload);
    navigationMode = NavigateRequestMode::NORMAL;
}

template <typename T, std::enable_if_t<!std::is_base_of_v<IHasPayload, T>, int>>
void MenuManager::NavigateMenu()
{
    static_assert(std::is_base_of<Menu, T>::value, "T must be derived from Menu");

    nextMenu = std::make_shared<T>();
    navigationMode = NavigateRequestMode::NORMAL;
}

template <typename T, std::enable_if_t<std::is_base_of_v<IHasPayload, T>, int>>
void MenuManager::NavigateReplacementMenu(std::shared_ptr<Payload> payload)
{
    static_assert(std::is_base_of<Menu, T>::value, "T must be derived from Menu");

    if (payload == nullptr)
        throw std::invalid_argument("Payload must be given for this type of Menu");

    nextMenu = std::make_shared<T>();
    dynamic_cast<IHasPayload *>(nextMenu.get())->SetPayload(payload);
    navigationMode = NavigateRequestMode::REPLACEMENT;
}

template <typename T, std::enable_if_t<!std::is_base_of_v<IHasPayload, T>, int>>
void MenuManager::NavigateReplacementMenu()
{
    static_assert(std::is_base_of<Menu, T>::value, "T must be derived from Menu");

    nextMenu = std::make_shared<T>();
    navigationMode = NavigateRequestMode::REPLACEMENT;
}

void MenuManager::BackMenu()
{
    if (menuStack.empty())
        return;

    nextMenu = nullptr;
    navigationMode = NavigateRequestMode::BACK;
}

void MenuManager::DoRequestedNavigation()
{
    switch (navigationMode)
    {

    case NavigateRequestMode::REPLACEMENT:
    {
        while (!menuStack.empty())
        {
            std::shared_ptr<Menu> oldMenu = menuStack.top();

            // TODO: oldMenu->Close()

            menuStack.pop();
        }
    }

    case NavigateRequestMode::NORMAL:
    {
        navigationMode = NavigateRequestMode::NOTHING;

        menuStack.push(nextMenu);

        nextMenu->ResetInteractions();
        nextMenu->OnInit();
        nextMenu->Show();

        break;
    }

    case NavigateRequestMode::BACK:
    {
        navigationMode = NavigateRequestMode::NOTHING;

        if (menuStack.empty())
            return;

        {
            /* Remove the old one */
            std::shared_ptr<Menu> menu = menuStack.top();

            // TODO: Consider adding menu->Close()

            menuStack.pop();
        }

        if (menuStack.empty())
            return;

        {
            std::shared_ptr<Menu> menu = menuStack.top();

            menu->ResetInteractions();
            menu->OnInit();
            menu->Show();
        }
        break;
    }

    case NavigateRequestMode::NOTHING: // App termination!!!
        break;
    }
}

template void MenuManager::NavigateMenu<HomeMenu>();
template void MenuManager::NavigateMenu<StudentLogin>();
template void MenuManager::NavigateMenu<CommissionMemberLogin>();
template void MenuManager::NavigateMenu<NewInternshipApplicationMenu>();
template void MenuManager::NavigateMenu<MyApplicationsMenu>();
template void MenuManager::NavigateMenu<ApplicationDetailsMenu>(std::shared_ptr<Payload> payload);
template void MenuManager::NavigateMenu<EditReturnedApplicationsMenu>();
template void MenuManager::NavigateMenu<PendingApplicationMenu>();
template void MenuManager::NavigateMenu<MyTerminationsMenu>();
template void MenuManager::NavigateMenu<TerminationDetailsMenu>(std::shared_ptr<Payload> payload);
template void MenuManager::NavigateMenu<ReviewInternshipListMenu>();
template void MenuManager::NavigateMenu<PendingTerminationsMenu>();
template void MenuManager::NavigateMenu<ReviewInternshipMenu>(std::shared_ptr<Payload> payload);
template void MenuManager::NavigateMenu<InternshipResultListMenu>();
template void MenuManager::NavigateMenu<InternshipResultMenu>(std::shared_ptr<Payload> payload);
template void MenuManager::NavigateMenu<MyResultsMenu>();

template void MenuManager::NavigateReplacementMenu<StudentPanel>();
template void MenuManager::NavigateReplacementMenu<CommissionMemberPanel>();
template void MenuManager::NavigateReplacementMenu<HomeMenu>();