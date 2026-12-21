#pragma once

#include <iomanip>
#include <iostream>
#include <cassert>
#include <limits>

#include "InteractionManager.h"

#include "Date.h"
#include "PhoneNumber.h"

#include "Payload.h"

/**
 *
 * Workflow of menu:
 *
 * Firstly calls Init -> Setup for interactions, user data, etc... Must be overridden
 *
 * Clears the console screen
 *
 * Draws title -> User must override ShowTitle function
 *
 * Draws content if overridden -> if user overrided the ShowContent function
 *      Do NOT call base ShowContent function inside overridden ones
 *
 * Shows the list of interactions
 *
 * Awaits for user input to trigger interaction
 *
 *
 *  */

class Menu
{
public:
    virtual ~Menu();
    Menu();
    Menu(int labelWidth); // Label width constructor overload

    Menu(const Menu &) = delete;
    Menu &operator=(const Menu &) = delete;

    virtual void OnInit() = 0;
    void Show();

    void ResetInteractions()
    {
        if (interactionManager)
            interactionManager->Reset();
    }

protected:
    virtual void OnShowTitle() = 0;
    virtual void OnShowContent() {};

    void EnableContentSection() { showsContent = true; }

public:
    // titleWidth: -1 means to use labelWidth
    template <typename T>
    void WriteField(const std::string &title, const T &value, int titleWidth = -1, const std::string &suffix = "", bool is_right = false);

protected:
    /* Utils for menus */
    template <typename T>
    T GetInputFromUser(const std::string &label)
    {
        // Do not want to instantiate explicitly, so the body is in the header

        return GetLabeledInput<T>(label + ": ");
    }

private:
    template <typename T>
    T GetLabeledInput(const std::string &label)
    {
        T input;

        while (true)
        {
            std::cout << label;
            if (!(std::cin >> input))
            {
                std::cout << "Gecersiz veri girildi!" << std::endl;
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                continue;
            }
            else
            {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // To prevent next getlines instantly take \n as input

                return input;
            }
        }
    }

protected:
    InteractionManager *interactionManager;

private:
    bool showsContent;

protected:
    const int labelWidth;
};

template <>
inline bool Menu::GetInputFromUser<bool>(const std::string &label)
{
    return GetLabeledInput<bool>(label + " | (1 - Evet, 0 - Hayir): ");
}

template <>
inline std::string Menu::GetInputFromUser<std::string>(const std::string &label)
{
    std::string input;

    std::cout << label << ": ";
    std::getline(std::cin, input); // we dont need to use GetLabeledInput here

    return input;
}

template <>
inline Date Menu::GetInputFromUser<Date>(const std::string &label)
{
    Date date;
    while (true)
    {
        std::string input;

        std::cout << label << " | (GG.AA.YYYY): ";
        std::getline(std::cin, input); // We are using string here, so we do not have to use GetLabeledInput here

        // To ignore \n
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        try
        {
            date = Date(input); // Date constructor might throw an exception, so we are catching it here
        }
        catch (const std::exception &err)
        {
            std::cout << "Gecersiz tarih girildi. Tekrar deneyin!" << std::endl;
            continue;
        }
        break;
    }

    return std::move(date);
}

template <>
inline PhoneNumber Menu::GetInputFromUser<PhoneNumber>(const std::string &label)
{
    PhoneNumber date;
    while (true)
    {
        std::string input;

        std::cout << label << " | (+90... , 90... , 0..., ...): ";
        std::getline(std::cin, input); // We are using string here, so we do not have to use GetLabeledInput here

        // To ignore \n
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');

        try
        {
            date = PhoneNumber(input); // Date constructor might throw an exception, so we are catching it here
        }
        catch (const std::exception &err)
        {
            std::cout << "Gecersiz telefon numarasi girildi. Tekrar deneyin!" << std::endl;
            continue;
        }
        break;
    }

    return std::move(date);
}

template <typename T>
inline void Menu::WriteField(const std::string &title, const T &value, int titleWidth, const std::string &suffix, bool is_right)
{
    if (titleWidth == -1)
        titleWidth = labelWidth;

    std::cout << std::setw(titleWidth) << (is_right ? std::right : std::left) << title << ": " << value;

    if (!suffix.empty())
        std::cout << " " << suffix;

    std::cout << std::endl;
}
