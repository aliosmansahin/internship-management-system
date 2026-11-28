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

    fields = {
    {1, "Kurum/Kurulus Adi",
     [&]() { std::cout << firmName; },
     [&]() { firmName = GetInputFromUser<std::string>("Kurum/Kurulus Adi"); }},

    {2, "Kurum/Kurulus Adresi",
     [&]() { std::cout << firmAddress; },
     [&]() { firmAddress = GetInputFromUser<std::string>("Kurum/Kurulus Adresi"); }},

    {3, "Uretim/Hizmet Alani",
     [&]() { std::cout << serviceField; },
     [&]() { serviceField = GetInputFromUser<std::string>("Uretim/Hizmet Alani"); }},

    {4, "Telefon Numarasi",
     [&]() { std::cout << phoneNumber; },
     [&]() { phoneNumber = GetInputFromUser<unsigned long long>("Telefon Numarasi"); }},

    {5, "E-Posta Adresi",
     [&]() { std::cout << email; },
     [&]() { email = GetInputFromUser<std::string>("E-Posta Adresi"); }},

    {6, "Web Adresi",
     [&]() { std::cout << website; },
     [&]() { website = GetInputFromUser<std::string>("Web Adresi"); }},

    {7, "Yetkili Kisi Adi ve Soyadi",
     [&]() { std::cout << authorizedPersonFullname; },
     [&]() { authorizedPersonFullname = GetInputFromUser<std::string>("Yetkili Kisi Adi ve Soyadi"); }},

    {8, "Yetkili Kisi Gorevi",
     [&]() { std::cout << authorizedPersonDuty; },
     [&]() { authorizedPersonDuty = GetInputFromUser<std::string>("Yetkili Kisi Gorevi"); }},

    {9, "Yetkili Kisi E-Posta Adresi",
     [&]() { std::cout << authorizedPersonEmail; },
     [&]() { authorizedPersonEmail = GetInputFromUser<std::string>("Yetkili Kisi E-Posta Adresi"); }},

    {10, "Yetkili Kisi Unvani",
     [&]() { std::cout << authorizedPersonTitle; },
     [&]() { authorizedPersonTitle = GetInputFromUser<std::string>("Yetkili Kisi Unvani"); }},

    {11, "AR-GE Faaliyet Durumu",
     [&]() { std::cout << (rdActivityStatus ? "Evet" : "Hayir"); },
     [&]() { rdActivityStatus = GetInputFromUser<bool>("AR-GE Faaliyet Durumu"); }},

    {12, "Cumartesi Calisma Durumu",
     [&]() { std::cout << (saturdayWorkStatus ? "Evet" : "Hayir"); },
     [&]() { saturdayWorkStatus = GetInputFromUser<bool>("Cumartesi Calisma Durumu"); }},

    {13, "Staj Baslangic Tarihi",
     [&]() { std::cout << internshipStart.GetDateFormatted(); },
     [&]() { internshipStart = GetInputFromUser<Date>("Staj Baslangic Tarihi"); }},

    {14, "Staj Bitis Tarihi",
     [&]() { std::cout << internshipEnd.GetDateFormatted(); },
     [&]() { internshipEnd = GetInputFromUser<Date>("Staj Bitis Tarihi"); }},

    {15, "Talep Edilen Gun Sayisi",
     [&]() { std::cout << requestedDays; },
     [&]() { requestedDays = GetInputFromUser<int>("Talep Edilen Gun Sayisi"); }}
    };
}

void NewInternshipApplicationMenu::OnShowTitle()
{
    std::cout << "=========== YENI STAJ BASVURUSU ===========" << std::endl;
}

void NewInternshipApplicationMenu::GetApplicationInputs()
{
    GetFields();

    ConfirmForInputs();
}

void NewInternshipApplicationMenu::ConfirmForInputs()
{
    std::cout << std::endl;
    std::cout << "----- Basvuru Taslagi -----" << std::endl;

    PrintFields();

    std::cout << std::endl;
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
        std::cout << std::endl;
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
    std::cout << std::endl;
    std::cout << "----- Basvuruyu Duzenle -----" << std::endl;
    std::cout << "Duzenlemek istediginiz bilgiyi basindaki sayiyi secerek guncelleyin." << std::endl;

    PrintFields();

    MakeApplicationFieldGroup();
}

void NewInternshipApplicationMenu::MakeApplicationFieldGroup()
{
    auto editGroup = interactionManager->MakeInteractionGroup("edit", false);

    editGroup->AddInteraction("Tamam", [&]() {
        ConfirmForInputs();
        });

    for (int i = 0; i < fields.size(); ++i) {
        editGroup->AddInteraction(fields[i].label, [&, i]() {
            fields[i].editField();

            MakeApplicationFieldGroup(); // Recursive call to get another edit input
            });
    }

    interactionManager->UseNextGroup("edit");
}

void NewInternshipApplicationMenu::PrintFields()
{
    for (const auto& field : fields)
    {
        if (field.id == 1) {
            std::cout << std::endl << "---- Genel Bilgiler ----" << std::endl;
        }
        else if (field.id == 7) {
            std::cout << std::endl << "---- Yetkili Bilgileri ----" << std::endl;
        }
        else if (field.id == 11) {
            std::cout << std::endl << "---- Calisma Kosullari ----" << std::endl;
        }
        else if (field.id == 13) {
            std::cout << std::endl << "---- Staj Suresi ----" << std::endl;
        }

        std::cout << field.label << ": ";
        field.printValue();

        std::cout << std::endl;
    }
}

void NewInternshipApplicationMenu::GetFields()
{
    for (size_t i = 0; i < fields.size(); ++i) {
        /* Get all fields */
        if (fields[i].id == 1) {
            std::cout << std::endl << "---- Genel Bilgiler ----" << std::endl;
        }
        else if (fields[i].id == 7) {
            std::cout << std::endl << "---- Yetkili Bilgileri ----" << std::endl;
        }
        else if (fields[i].id == 11) {
            std::cout << std::endl << "---- Calisma Kosullari ----" << std::endl;
        }
        else if (fields[i].id == 13) {
            std::cout << std::endl << "---- Staj Suresi ----" << std::endl;
        }

        fields[i].editField();
    }
}
