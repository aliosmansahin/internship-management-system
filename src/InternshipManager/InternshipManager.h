#pragma once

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
};