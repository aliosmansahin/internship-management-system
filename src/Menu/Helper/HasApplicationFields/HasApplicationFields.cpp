#include "HasApplicationFields.h"

#include <iostream>

#include "InternshipManager.h"

#include "CodeToString.h"

void HasApplicationFields::InitHasApplicationFields(HasApplicationFieldsMode mode)
{
    this->currentMode = mode;

    fields = {
        {1, "Kurum/Kurulus Adi",
         [&]()
         { std::cout << firmName; },
         [&]()
         { firmName = GetInputFromUser<std::string>("Kurum/Kurulus Adi"); }},

        {2, "Kurum/Kurulus Adresi",
         [&]()
         { std::cout << firmAddress; },
         [&]()
         { firmAddress = GetInputFromUser<std::string>("Kurum/Kurulus Adresi"); }},

        {3, "Uretim/Hizmet Alani",
         [&]()
         { std::cout << serviceField; },
         [&]()
         { serviceField = GetInputFromUser<std::string>("Uretim/Hizmet Alani"); }},

        {4, "Telefon Numarasi",
         [&]()
         { std::cout << phoneNumber.GetNumber(); },
         [&]()
         { phoneNumber = GetInputFromUser<PhoneNumber>("Telefon Numarasi"); }},

        {5, "E-Posta Adresi",
         [&]()
         { std::cout << email; },
         [&]()
         { email = GetInputFromUser<std::string>("E-Posta Adresi"); }},

        {6, "Web Adresi",
         [&]()
         { std::cout << website; },
         [&]()
         { website = GetInputFromUser<std::string>("Web Adresi"); }},

        {7, "Yetkili Kisi Adi ve Soyadi",
         [&]()
         { std::cout << authorizedPersonFullname; },
         [&]()
         { authorizedPersonFullname = GetInputFromUser<std::string>("Yetkili Kisi Adi ve Soyadi"); }},

        {8, "Yetkili Kisi Gorevi",
         [&]()
         { std::cout << authorizedPersonDuty; },
         [&]()
         { authorizedPersonDuty = GetInputFromUser<std::string>("Yetkili Kisi Gorevi"); }},

        {9, "Yetkili Kisi E-Posta Adresi",
         [&]()
         { std::cout << authorizedPersonEmail; },
         [&]()
         { authorizedPersonEmail = GetInputFromUser<std::string>("Yetkili Kisi E-Posta Adresi"); }},

        {10, "Yetkili Kisi Unvani",
         [&]()
         { std::cout << authorizedPersonTitle; },
         [&]()
         { authorizedPersonTitle = GetInputFromUser<std::string>("Yetkili Kisi Unvani"); }},

        {11, "AR-GE Faaliyet Durumu",
         [&]()
         { std::cout << (rdActivityStatus ? "Evet" : "Hayir"); },
         [&]()
         { rdActivityStatus = GetInputFromUser<bool>("AR-GE Faaliyet Durumu"); }},

        {12, "Cumartesi Calisma Durumu",
         [&]()
         { std::cout << (saturdayWorkStatus ? "Evet" : "Hayir"); },
         [&]()
         { saturdayWorkStatus = GetInputFromUser<bool>("Cumartesi Calisma Durumu"); }},

        {13, "Staj Baslangic Tarihi",
         [&]()
         { std::cout << internshipStart.GetDateFormatted(); },
         [&]()
         { internshipStart = GetInputFromUser<Date>("Staj Baslangic Tarihi"); }},

        {14, "Staj Bitis Tarihi",
         [&]()
         { std::cout << internshipEnd.GetDateFormatted(); },
         [&]()
         { internshipEnd = GetInputFromUser<Date>("Staj Bitis Tarihi"); }},

        {15, "Talep Edilen Gun Sayisi",
         [&]()
         { std::cout << requestedDays; },
         [&]()
         { requestedDays = GetInputFromUser<int>("Talep Edilen Gun Sayisi"); }}};
}

void HasApplicationFields::ConfirmInputs()
{
    switch (currentMode)
    {
    case HasApplicationFieldsMode::CREATE:
        return ConfirmInputsForCreating();
    case HasApplicationFieldsMode::UPDATE:
        return ConfirmInputsForUpdating();
    }
}

void HasApplicationFields::ConfirmInputsForCreating()
{
    std::cout << std::endl;
    std::cout << "----- Basvuru Taslagi -----" << std::endl;

    PrintFields();

    std::cout << std::endl;
    std::cout << "Girdileriniz ile basvuru olusturulsun mu?" << std::endl;

    auto confirmGroup = interactionManager->MakeInteractionGroup("confirm");
    confirmGroup->AddInteraction("Girdileri Duzenle", [&]()
                                 { EditApplicationFields(); });
    confirmGroup->AddInteraction("Evet", [&]()
                                 { HandleApplicationByMode(); });

    interactionManager->UseNextGroup("confirm");
}

void HasApplicationFields::ConfirmInputsForUpdating()
{
    std::cout << std::endl;
    std::cout << "----- Basvuru Duzenleme Taslagi -----" << std::endl;

    PrintFields();

    std::cout << std::endl;
    std::cout << "Basvuru girdiginiz verilerle guncellensin mi?" << std::endl;

    auto confirmGroup = interactionManager->MakeInteractionGroup("confirm");
    confirmGroup->AddInteraction("Girdileri Duzenle", [&]()
                                 { EditApplicationFields(); });
    confirmGroup->AddInteraction("Evet", [&]()
                                 { HandleApplicationByMode(); });

    interactionManager->UseNextGroup("confirm");
}

void HasApplicationFields::HandleApplicationByMode(bool ignoreWarnings)
{
    switch (currentMode)
    {
    case HasApplicationFieldsMode::CREATE:
        return CreateApplication(ignoreWarnings);
    case HasApplicationFieldsMode::UPDATE:
        return UpdateApplication(ignoreWarnings);
    }
}

void HasApplicationFields::CreateApplication(bool ignoreWarnings)
{
    /*
        Updated logic here:

        From now on, InternshipManager provides tests for creation and updating
        internship applications. So we have done some updates here,
        Test functions return an error list which can be usable while showing them to user.
        We call them before the main logic,
        thats because they throw the first error that happens.
        We can think that if the test gives us no error, so the main logic will be run properly

        Updated logic here 2:
        InternshipManager will provide a warning list, which will make the user confirm.

        NOTE: If there is an error, the ui do NOT show the warnings
    */

    TestResult testResult = InternshipManager::GetInstance()
                                .TestInternshipApplicationInputsForCreating(firmName,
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

    if (!testResult.errors.empty())
    {
        std::cout << std::endl;
        std::cout << "Basvuru olusturma asagidaki nedenlerle basarisiz oldu:" << std::endl;

        for (const auto &error : testResult.errors)
        {
            std::cout << " - " << Convert::ErrorCodeToString(error) << std::endl;
        }

        goto application_creation_failure;
    }
    else if (!testResult.warnings.empty() && !ignoreWarnings)
    {
        std::cout << std::endl;
        std::cout << "Basvuru olusturma bazi uyarilarla karsilasti:" << std::endl;

        for (const auto &warning : testResult.warnings)
        {
            std::cout << " - " << Convert::WarningCodeToString(warning) << std::endl;
        }

        std::cout << std::endl;
        std::cout << "Halen daha basvuru yapabilirsiniz, fakat uyarilari dikkate alin." << std::endl;

        goto application_creation_warns;
    }
    else
    {
        try
        {
            InternshipManager::GetInstance()
                .CreateInternshipApplication(
                    InternshipApplicationInputData{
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
                        requestedDays });
        }
        catch (InternshipManagerErrorCodes error)
        {
            std::cout << std::endl;
            std::cout << "Basvuru olusturulamadi!" << std::endl;
            std::cout << "HATA: " << Convert::ErrorCodeToString(error) << std::endl;

            goto application_creation_failure;
        }

        goto application_creation_success;
    }

application_creation_warns: // GOTO label for warnings
    {
        auto warningGroup = interactionManager->MakeInteractionGroup("warning");
        warningGroup->AddInteraction("Girdileri Duzenle", [&]()
                                     { EditApplicationFields(); });
        warningGroup->AddInteraction("Yeniden Dene", [&]()
                                     { HandleApplicationByMode(); });
        warningGroup->AddInteraction("Basvuruyu Yinede Gonder", [&]()
                                     { HandleApplicationByMode(true); }); // Retry with warning ignorances

        interactionManager->UseNextGroup("warning");

        return;
    }

application_creation_failure: // GOTO label for failure
    {
        auto errorGroup = interactionManager->MakeInteractionGroup("error");
        errorGroup->AddInteraction("Girdileri Duzenle", [&]()
                                   { EditApplicationFields(); });
        errorGroup->AddInteraction("Yeniden Dene", [&]()
                                   { HandleApplicationByMode(); });

        interactionManager->UseNextGroup("error");

        return;
    }

application_creation_success: // GOTO label for success
    {
        std::cout << std::endl;

        std::cout << "Basvuru olusturuldu" << std::endl;

        auto doneGroup = interactionManager->MakeInteractionGroup("done");

        interactionManager->UseNextGroup("done");
    }
}

void HasApplicationFields::EditApplicationFields()
{
    std::cout << std::endl;
    std::cout << "----- Basvuruyu Duzenle -----" << std::endl;
    std::cout << "Duzenlemek istediginiz bilgiyi basindaki sayiyi secerek guncelleyin." << std::endl;

    PrintFields();

    MakeApplicationFieldGroup();
}

void HasApplicationFields::UpdateApplication(bool ignoreWarnings)
{
    /*
        Same as creation logic, See CreateApplication function
    */
    TestResult testResult = InternshipManager::GetInstance()
                                .TestInternshipApplicationInputsForUpdating(id,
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

    if (!testResult.errors.empty())
    {
        std::cout << std::endl;
        std::cout << "Basvuru guncelleme asagidaki nedenlerle basarisiz oldu:" << std::endl;

        for (const auto &error : testResult.errors)
        {
            std::cout << " - " << Convert::ErrorCodeToString(error) << std::endl;
        }

        goto application_updating_failure;
    }
    else if (!testResult.warnings.empty() && !ignoreWarnings)
    {
        std::cout << std::endl;
        std::cout << "Basvuru guncelleme bazi uyarilarla karsilasti:" << std::endl;

        for (const auto &warning : testResult.warnings)
        {
            std::cout << " - " << Convert::WarningCodeToString(warning) << std::endl;
        }

        std::cout << std::endl;
        std::cout << "Halen daha basvuruyu guncelleyebilirsiniz, fakat uyarilari dikkate alin." << std::endl;

        goto application_updating_warns;
    }
    else
    {
        try
        {
            InternshipManager::GetInstance()
                .UpdateInternshipApplication(
                    id,
                    InternshipApplicationInputData{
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
                        requestedDays });
        }
        catch (InternshipManagerErrorCodes error)
        {
            std::cout << std::endl;
            std::cout << "Basvuru guncellenemedi!" << std::endl;
            std::cout << "HATA: " << Convert::ErrorCodeToString(error) << std::endl;

            goto application_updating_failure;
        }

        goto application_updating_success;
    }

application_updating_warns: // GOTO label for warnings
    {
        auto warningGroup = interactionManager->MakeInteractionGroup("warning");
        warningGroup->AddInteraction("Girdileri Duzenle", [&]()
                                     { EditApplicationFields(); });
        warningGroup->AddInteraction("Yeniden Dene", [&]()
                                     { HandleApplicationByMode(); });
        warningGroup->AddInteraction("Basvuruyu Yinede Guncelle", [&]()
                                     { HandleApplicationByMode(true); }); // Retry with warning ignorances

        interactionManager->UseNextGroup("warning");

        return;
    }

application_updating_failure: // GOTO label for failure
    {
        auto errorGroup = interactionManager->MakeInteractionGroup("error");
        errorGroup->AddInteraction("Girdileri Duzenle", [&]()
                                   { EditApplicationFields(); });
        errorGroup->AddInteraction("Yeniden Dene", [&]()
                                   { HandleApplicationByMode(); });

        interactionManager->UseNextGroup("error");

        return;
    }

application_updating_success: // GOTO label for success
    {
        std::cout << std::endl;

        std::cout << "Basvuru guncellendi" << std::endl;

        auto doneGroup = interactionManager->MakeInteractionGroup("done");

        interactionManager->UseNextGroup("done");
    }
}

void HasApplicationFields::MakeApplicationFieldGroup()
{
    auto editGroup = interactionManager->MakeInteractionGroup("edit", false);

    editGroup->AddInteraction("Tamam", [&]()
                              { ConfirmInputs(); });

    for (int i = 0; i < fields.size(); ++i)
    {
        editGroup->AddInteraction(fields[i].label, [&, i]()
                                  {
                                      fields[i].editField();

                                      MakeApplicationFieldGroup(); // Recursive call to get another edit input
                                  });
    }

    interactionManager->UseNextGroup("edit");
}

void HasApplicationFields::PrintFields()
{
    for (const auto &field : fields)
    {
        if (field.id == 1)
        {
            std::cout << std::endl
                      << "---- Genel Bilgiler ----" << std::endl;
        }
        else if (field.id == 7)
        {
            std::cout << std::endl
                      << "---- Yetkili Bilgileri ----" << std::endl;
        }
        else if (field.id == 11)
        {
            std::cout << std::endl
                      << "---- Calisma Kosullari ----" << std::endl;
        }
        else if (field.id == 13)
        {
            std::cout << std::endl
                      << "---- Staj Suresi ----" << std::endl;
        }

        std::cout << field.label << ": ";
        field.printValue();

        std::cout << std::endl;
    }
}

void HasApplicationFields::GetFields()
{
    for (size_t i = 0; i < fields.size(); ++i)
    {
        /* Get all fields */
        if (fields[i].id == 1)
        {
            std::cout << std::endl
                      << "---- Genel Bilgiler ----" << std::endl;
        }
        else if (fields[i].id == 7)
        {
            std::cout << std::endl
                      << "---- Yetkili Bilgileri ----" << std::endl;
        }
        else if (fields[i].id == 11)
        {
            std::cout << std::endl
                      << "---- Calisma Kosullari ----" << std::endl;
        }
        else if (fields[i].id == 13)
        {
            std::cout << std::endl
                      << "---- Staj Suresi ----" << std::endl;
        }

        fields[i].editField();
    }
}

void HasApplicationFields::SetFields(const InternshipApplicationData &data)
{
    /*
        Sets the id if only in the UPDATE mode,
        (maybe we do not have to do the check,
        because this function will be used while updating the application data mostly)
    */
    if (currentMode == HasApplicationFieldsMode::UPDATE)
        id = data.id;

    firmName = data.firmName;
    firmAddress = data.firmAddress;
    serviceField = data.serviceField;
    phoneNumber = data.phoneNumber;
    email = data.email;
    website = data.website;
    authorizedPersonFullname = data.authorizedPersonFullname;
    authorizedPersonDuty = data.authorizedPersonDuty;
    authorizedPersonEmail = data.authorizedPersonEmail;
    authorizedPersonTitle = data.authorizedPersonTitle;
    rdActivityStatus = data.rdActivityStatus;
    saturdayWorkStatus = data.saturdayWorkStatus;
    internshipStart = data.internshipStart;
    internshipEnd = data.internshipEnd;
    requestedDays = data.requestedDays;
}
