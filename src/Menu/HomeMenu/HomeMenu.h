#pragma once

#include "Menu.h"

class HomeMenu : public Menu
{
public:
	HomeMenu(bool hasPrev) : Menu(hasPrev) {}

	void Init() override;
	void ShowTitle() override;

private:
};