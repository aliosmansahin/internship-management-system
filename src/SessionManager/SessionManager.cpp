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
    return nullptr;
}
