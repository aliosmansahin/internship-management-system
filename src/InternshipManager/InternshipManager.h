#pragma once

#include <unordered_map>

#include "InternshipApplication.h"

class InternshipManager
{
public:
    static InternshipManager &GetInstance()
    {
        static InternshipManager manager;
        return manager;
    }

private:
    InternshipManager();
    ~InternshipManager();

private:
    void LoadAllInternshipApplications();

private:
    std::unordered_map<unsigned long long, std::unique_ptr<InternshipApplication>> internshipApplications;
};