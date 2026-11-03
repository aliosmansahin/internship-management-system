#pragma once

#include <iostream>
#include <cassert>

#include "InteractionManager.h"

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
    InteractionManager *interactionManager;

private:
    bool showsContent;
};