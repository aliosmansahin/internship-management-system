#pragma once

#include "Menu.h"

class HomeMenu : public Menu
{
public:
	HomeMenu() : Menu() {};

	void Init() override;
	void ShowTitle() override;
	
private:
};