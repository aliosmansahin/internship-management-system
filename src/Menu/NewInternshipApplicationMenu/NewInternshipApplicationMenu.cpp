#include "NewInternshipApplicationMenu.h"

#include "Date.h"

#include "InternshipManager.h"

void NewInternshipApplicationMenu::OnInit()
{
    auto mainGroup = interactionManager->MakeInteractionGroup("main");

    mainGroup->AddInteraction("Basvuru Olustur", [&]()
                              { CreateApplication(); });

    auto doneGroup = interactionManager->MakeInteractionGroup("done");

    interactionManager->UseNextGroup("main");
}

void NewInternshipApplicationMenu::OnShowTitle()
{
    std::cout << "=========== YENI STAJ BASVURUSU ===========" << std::endl;
}

void NewInternshipApplicationMenu::CreateApplication()
{
    std::cout << "---- Kurum Bilgileri ----" << std::endl;

    std::string firmName = GetInputFromUser<std::string>("Kurum/Kurulus Adi");
    std::string firmAddress = GetInputFromUser<std::string>("Kurum/Kurulus Adresi");
    std::string serviceField = GetInputFromUser<std::string>("Uretim/Hizmet Alani");
    unsigned long long phoneNumber = GetInputFromUser<unsigned long long>("Telefon Numarasi");
    std::string email = GetInputFromUser<std::string>("E-Posta Adresi");
    std::string website = GetInputFromUser<std::string>("Web Adresi");

    std::cout << std::endl;

    std::cout << "---- Yetkili Bilgileri ----" << std::endl;

    std::string authorizedPersonFullname = GetInputFromUser<std::string>("Yetkili Kisi Adi ve Soyadi");
    std::string authorizedPersonDuty = GetInputFromUser<std::string>("Yetkili Kisi Gorevi");
    std::string authorizedPersonEmail = GetInputFromUser<std::string>("Yetkili Kisi E-Posta Adresi");
    std::string authorizedPersonTitle = GetInputFromUser<std::string>("Yetkili Kisi Unvani");

    std::cout << std::endl;

    std::cout << "---- Calisma Kosullari ---- " << std::endl;

    bool rdActivityStatus = GetInputFromUser<bool>("AR-GE Faaliyet Durumu");
    bool saturdayWorkStatus = GetInputFromUser<bool>("Cumartesi Calisma Durumu");

    std::cout << std::endl;

    std::cout << "---- Staj Suresi ----" << std::endl;
    Date internshipStart = GetInputFromUser<Date>("Staj Baslangic Tarihi");
    Date internshipEnd = GetInputFromUser<Date>("Staj Bitis Tarihi");
    int requestedDays = GetInputFromUser<int>("Talep Edilen Gun Sayisi");

    InternshipManager::GetInstance().CreateInternshipApplication(
        firmName,
        firmAddress,
        serviceField,
        phoneNumber,
        email,
        website,
        authorizedPersonFullname,
        authorizedPersonDuty,
        authorizedPersonEmail,
        authorizedPersonTitle,
        rdActivityStatus,
        saturdayWorkStatus,
        internshipStart,
        internshipEnd,
        requestedDays);

    std::cout << std::endl;

    std::cout << "Basvuru olusturuldu" << std::endl;

    interactionManager->UseNextGroup("done");
}
