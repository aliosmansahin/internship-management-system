#include "Interaction.h"

Interaction::Interaction(const std::string& text, const std::function<void()>& callback)
{
	this->text = text;
	this->callback = callback;
}

void Interaction::Execute()
{
	callback();
}

void Interaction::Show()
{
	std::cout << text << std::endl;
}
