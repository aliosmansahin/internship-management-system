#include "CommissionMemberLogin.h"

#include "SessionManager.h"
#include "MenuManager.h"

void CommissionMemberLogin::OnInit()
{
    auto mainGroup = interactionManager->MakeInteractionGroup("main");

    mainGroup->AddInteraction("Giris Yap", [&]()
                              { Login(); });

    auto tryAgainGroup = interactionManager->MakeInteractionGroup("try_again");

    tryAgainGroup->AddInteraction("Tekrar Dene", [&]()
                                  { Login(); });

    interactionManager->UseNextGroup("main");
}

void CommissionMemberLogin::OnShowTitle()
{
    std::cout << "--------------------------" << std::endl;
    std::cout << "STAJ KOMISYONU GIRISI" << std::endl;
    std::cout << "--------------------------" << std::endl;
}

void CommissionMemberLogin::Login()
{
    std::string username = GetInputFromUser<std::string>("Kullanici Adi");
    std::string password = GetInputFromUser<std::string>("Sifre");

    if (SessionManager::GetInstance().LoginAsCommissionMember(username, password))
    {
        MenuManager::GetInstance().NavigateReplacementMenu<CommissionMemberPanel>();
    }
    else
    {
        std::cout << "Staj komisyonu bulunamadi!" << std::endl;

        interactionManager->UseNextGroup("try_again");
    }
}
