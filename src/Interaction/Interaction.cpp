#include "Interaction.h"

Interaction::Interaction(const std::string &text, const std::function<void()> callback)
{
	this->text = text;
	this->callback = callback;
}

void Interaction::Execute()
{
	callback();
}

void Interaction::Show() const
{
	std::cout << text << std::endl;
}
