#pragma once

#include "Menu.h"

class StudentLogin : public Menu
{
public:
	StudentLogin(bool hasPrev) : Menu(hasPrev) {}

	void Init() override;
	void ShowTitle() override;

private:
};