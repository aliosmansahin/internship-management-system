#pragma once

#include "Menu.h"

class StudentLogin : public Menu
{
public:
	StudentLogin() : Menu() {}

	void OnInit() override;
	void OnShowTitle() override;

private:
	void Login();

private:
};