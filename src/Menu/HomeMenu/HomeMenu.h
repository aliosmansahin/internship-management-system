#pragma once

#include "Menu.h"

class HomeMenu : public Menu
{
public:
	HomeMenu() : Menu() {}

	void OnInit() override;
	void OnShowTitle() override;

private:
};