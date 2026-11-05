#include "InternshipManager.h"

#include "FileHandler.h"
#include "Date.h"

#include <iostream>

InternshipManager::InternshipManager()
{
    /*
        Here, the class loads all the internship applications, end requests, etc...,
        We are loading all data from files,
        so it is the efficient way to store them in the ram
    */

    LoadAllInternshipApplications();
}

InternshipManager::~InternshipManager()
{
    // TODO: Save data
}

void InternshipManager::LoadAllInternshipApplications()
{
    FileHandler handler("basvurular.txt", "=", FileHandlerMode::READ);

    if (!handler.IsOpen())
        return;

    /* This sequence requires the input file guarantee, last line of file is empty line */
    while (!handler.IsEndOfFile())
    {
        /* Create the internship application, after that, use all data until reaching empty line */
        auto internshipApplication = std::make_unique<InternshipApplication>(handler);

        internshipApplications.insert({internshipApplication->GetApplicationId(), std::move(internshipApplication)});
    }
}
