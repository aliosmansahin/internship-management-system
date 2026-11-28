#include "NewInternshipApplicationMenu.h"

#include "Date.h"

#include "InternshipManager.h"

void NewInternshipApplicationMenu::OnInit()
{
    auto mainGroup = interactionManager->MakeInteractionGroup("main");

    mainGroup->AddInteraction("Basvuru Olustur", [&]()
                              { GetApplicationInputs(); });

    auto doneGroup = interactionManager->MakeInteractionGroup("done");

    interactionManager->UseNextGroup("main");
}

void NewInternshipApplicationMenu::OnShowTitle()
{
    std::cout << "=========== YENI STAJ BASVURUSU ===========" << std::endl;
}

void NewInternshipApplicationMenu::GetApplicationInputs()
{
    std::cout << "---- Kurum Bilgileri ----" << std::endl;

    firmName = GetInputFromUser<std::string>("Kurum/Kurulus Adi");
    firmAddress = GetInputFromUser<std::string>("Kurum/Kurulus Adresi");
    serviceField = GetInputFromUser<std::string>("Uretim/Hizmet Alani");
    phoneNumber = GetInputFromUser<unsigned long long>("Telefon Numarasi");
    email = GetInputFromUser<std::string>("E-Posta Adresi");
    website = GetInputFromUser<std::string>("Web Adresi");

    std::cout << std::endl;

    std::cout << "---- Yetkili Bilgileri ----" << std::endl;

    authorizedPersonFullname = GetInputFromUser<std::string>("Yetkili Kisi Adi ve Soyadi");
    authorizedPersonDuty = GetInputFromUser<std::string>("Yetkili Kisi Gorevi");
    authorizedPersonEmail = GetInputFromUser<std::string>("Yetkili Kisi E-Posta Adresi");
    authorizedPersonTitle = GetInputFromUser<std::string>("Yetkili Kisi Unvani");

    std::cout << std::endl;

    std::cout << "---- Calisma Kosullari ---- " << std::endl;

    rdActivityStatus = GetInputFromUser<bool>("AR-GE Faaliyet Durumu");
    saturdayWorkStatus = GetInputFromUser<bool>("Cumartesi Calisma Durumu");

    std::cout << std::endl;

    std::cout << "---- Staj Suresi ----" << std::endl;
    internshipStart = GetInputFromUser<Date>("Staj Baslangic Tarihi");
    internshipEnd = GetInputFromUser<Date>("Staj Bitis Tarihi");
    requestedDays = GetInputFromUser<int>("Talep Edilen Gun Sayisi");

    ConfirmForInputs();
}

void NewInternshipApplicationMenu::ConfirmForInputs()
{
    std::cout << std::endl;
    std::cout << "----- Basvuru Taslağı -----" << std::endl
              << std::endl;

    std::cout << "---- Genel Bilgiler ----" << std::endl;
    std::cout << "Kurum/Kurulus Adi: " << firmName << std::endl;
    std::cout << "Kurum/Kurulus Adresi: " << firmAddress << std::endl;
    std::cout << "Uretim/Hizmet Alani: " << serviceField << std::endl;
    std::cout << "Telefon Numarasi: " << phoneNumber << std::endl;
    std::cout << "E-Posta Adresi: " << email << std::endl;
    std::cout << "Web Adresi: " << website << std::endl;
    std::cout << std::endl;

    std::cout << "---- Yetkili Bilgileri ----" << std::endl;
    std::cout << "Yetkili Kisi Adi ve Soyadi: " << authorizedPersonFullname << std::endl;
    std::cout << "Yetkili Kisi Gorevi: " << authorizedPersonDuty << std::endl;
    std::cout << "Yetkili Kisi E-Posta Adresi: " << authorizedPersonEmail << std::endl;
    std::cout << "Yetkili Kisi Unvani: " << authorizedPersonTitle << std::endl;
    std::cout << std::endl;

    std::cout << "---- Calisma Kosullari ----" << std::endl;
    std::cout << "AR-GE Faaliyet Durumu: " << (rdActivityStatus ? "Evet" : "Hayir") << std::endl;
    std::cout << "Cumartesi Calisma Durumu: " << (saturdayWorkStatus ? "Evet" : "Hayir") << std::endl;
    std::cout << std::endl;

    std::cout << "---- Staj Suresi ----" << std::endl;
    std::cout << "Staj Baslangic Tarihi: " << internshipStart.GetDateFormatted() << std::endl;
    std::cout << "Staj Bitis Tarihi: " << internshipEnd.GetDateFormatted() << std::endl;
    std::cout << "Talep Edilen Gun Sayisi: " << requestedDays << std::endl;
    std::cout << "---------------------------" << std::endl
              << std::endl;

    std::cout << "Girdileriniz ile basvuru olusturulsun mu?" << std::endl;

    auto confirmGroup = interactionManager->MakeInteractionGroup("confirm", false);
    confirmGroup->AddInteraction("Girdileri Duzenle", [&]()
                                 { EditApplication(); });
    confirmGroup->AddInteraction("Evet", [&]()
                                 { CreateApplication(); });

    interactionManager->UseNextGroup("confirm");
}

void NewInternshipApplicationMenu::CreateApplication()
{
    try
    {
        InternshipManager::GetInstance()
            .CreateInternshipApplication(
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
    }
    catch (InternshipManagerErrorCodes error)
    {
        std::cout << "Basvuru olusturulamadi!" << std::endl;
        std::cout << "Hata: " << InternshipManager::ErrorCodeToString(error) << std::endl;

        auto errorGroup = interactionManager->MakeInteractionGroup("error");
        errorGroup->AddInteraction("Girdileri Duzenle", [&]()
                                   { EditApplication(); });
        errorGroup->AddInteraction("Yeniden Dene", [&]()
                                   { CreateApplication(); });

        interactionManager->UseNextGroup("error");

        return;
    }

    std::cout << std::endl;

    std::cout << "Basvuru olusturuldu" << std::endl;

    interactionManager->UseNextGroup("done");
}

void NewInternshipApplicationMenu::EditApplication()
{
}
