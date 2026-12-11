#include "SessionManager.h"

#include "FileHandler.h"

const User *SessionManager::LoginAsStudent(int studentNumber)
{
    FileHandler handler("test_data/ogrenciler.txt", ";;;;", FileHandlerMode::READ);

    if (!handler.IsOpen())
        return nullptr;

    while (!handler.IsEndOfFile())
    {
        int number = handler.ReadNext<int>();

        /*
            In this system, student numbers are greater or equal to 100000

            We use this information to prevent garbage numbers comes from the file
            Not too much, but it works...
        */
        if (studentNumber >= 100000 && studentNumber == number)
        {
            // This is the student we want to login

            /* Get student data from file */
            std::string firstName = handler.ReadNext<std::string>();
            std::string lastName = handler.ReadNext<std::string>();

            std::string major = handler.ReadNext<std::string>();
            int semesterCount = handler.ReadNext<int>();

            user = std::make_unique<Student>(firstName, lastName, major, number, semesterCount);
            loginStatus = LoginStatus::STUDENT;

            return user.get();
        }
        else
        {
            // Next student comes in next line
            handler.MoveToNextLine();
        }
    }

    return nullptr;
}

const User *SessionManager::LoginAsCommissionMember(const std::string &userName, const std::string &password)
{
    FileHandler handler("test_data/komisyon.txt", ";;;", FileHandlerMode::READ);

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
                // This is the commission member we want to login

                /* Get commission member data from file */

                std::string firstName = handler.ReadNext<std::string>();
                std::string lastName = handler.ReadNext<std::string>();

                user = std::make_unique<CommissionMember>(firstName, lastName, commissionName);
                loginStatus = LoginStatus::COMMISSION_MEMBER;

                return user.get();
            }
            else
            {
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
    loginStatus = LoginStatus::LOGGED_OUT;
}
