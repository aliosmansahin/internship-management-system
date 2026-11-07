#pragma once

#include <iostream>
#include <cassert>

#include "InteractionManager.h"

#include "Date.h"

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

protected:
    /* Utils for menus */
    template <typename T>
    T GetInputFromUser(const std::string &label)
    {
        // Do not want to instantiate explicitly, so the body is in the header
        T input;

        std::cout << label << ": ";
        std::cin >> input;
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // To prevent next getlines instantly take \n as input

        return input;
    }

    template <>
    bool GetInputFromUser(const std::string &label)
    {
        bool input;

        std::cout << label << " | (1 - Evet, 0 - Hayir): ";

        std::cin >> input;

        return input;
    }

    template <>
    std::string GetInputFromUser(const std::string &label)
    {
        std::string input;

        std::cout << label << ": ";
        std::getline(std::cin, input);

        return input;
    }

    template <>
    Date GetInputFromUser(const std::string &label)
    {
        std::string input;

        std::cout << label << " | (GG.AA.YYYY): ";
        std::cin >> input;

        return Date(input);
    }

protected:
    std::shared_ptr<Payload> GetPayload() const { return payload; }

protected:
    InteractionManager *interactionManager;

private:
    bool showsContent;

private:
    std::shared_ptr<Payload> payload;
};