#include "CommissionMemberLogin.h"

#include "SessionManager.h"
#include "MenuManager.h"

void CommissionMemberLogin::Init()
{
    auto mainGroup = interactionManager->MakeInteractionGroup("main");

    mainGroup->AddInteraction("Giris Yap", [&]()
                              { Login(); });

    auto tryAgainGroup = interactionManager->MakeInteractionGroup("try_again");

    tryAgainGroup->AddInteraction("Tekrar Dene", [&]()
                                  { Login(); });

    interactionManager->UseNextGroup("main");
}

void CommissionMemberLogin::ShowTitle()
{
    std::cout << "--------------------------" << std::endl;
    std::cout << "STAJ KOMISYONU GIRISI" << std::endl;
    std::cout << "--------------------------" << std::endl;
}

void CommissionMemberLogin::Login()
{
    std::cout << "Kullanıcı Adı: ";

    std::string username;

    std::cin >> username;

    std::cout << "Sifre: ";

    std::string password;

    std::cin >> password;

    if (SessionManager::GetInstance().LoginAsCommissionMember(username, password).get())
    {
        // TODO: MenuManager::GetInstance().NavigateReplacementMenu<StudentPanel>();
    }
    else
    {
        std::cout << "Staj komisyonu bulunamadi!" << std::endl;

        interactionManager->UseNextGroup("try_again");
    }
}
