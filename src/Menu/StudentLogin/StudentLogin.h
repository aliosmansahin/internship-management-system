#pragma once

#include "Menu.h"

class StudentLogin : public Menu
{
public:
	StudentLogin() : Menu() {}

	void Init() override;
	void ShowTitle() override;

private:
	void Login();

private:
};