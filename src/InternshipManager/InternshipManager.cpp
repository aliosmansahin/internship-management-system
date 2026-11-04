#include "InternshipManager.h"

#include "FileHandler.h"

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

    // TODO: Read from file
}
