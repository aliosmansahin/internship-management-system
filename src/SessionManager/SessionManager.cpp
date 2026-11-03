#include "SessionManager.h"

#include "FileHandler.h"

std::shared_ptr<User> SessionManager::LoginAsStudent(int studentNumber)
{
    FileHandler handler("ogrenciler.txt", ";;;;", FileHandlerMode::READ);

    if (!handler.IsOpen())
        return nullptr;

    while (!handler.IsEndOfFile())
    {
        int number = handler.ReadNext<int>();

        if (studentNumber == number)
        {
            // This is the student we want to login

            // TODO: std::shared_ptr<Student> student = std::make_shared<Student>();
        }
        else
        {
            // Next student comes in next line
            handler.MoveToNextLine();
        }
    }

    return nullptr;
}

std::shared_ptr<User> SessionManager::LoginAsCommissionMember(const std::string &userName, const std::string &password)
{
    FileHandler handler("komisyon.txt", ";;;", FileHandlerMode::READ);

    if (!handler.IsOpen())
        return nullptr;

    while (!handler.IsEndOfFile())
    {
        std::string commissionName = handler.ReadNext<std::string>();

        if (userName == commissionName)
        {
            std::string commissionPassword = handler.ReadNext<std::string>();

            if (password == commissionPassword)
            {
                // TODO: std::shared_ptr<CommissionMember> commissionMember = std::make_shared<CommissionMember>();
                // return commissionMember;

                return nullptr;
            }
        }
        else
        {
            handler.MoveToNextLine();
        }
    }

    return nullptr;
}

void SessionManager::SignOut()
{
    user = nullptr; // Simply nullptr user
}
