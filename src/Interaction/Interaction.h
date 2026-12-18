#pragma once

#include <functional>
#include <iostream>
#include <string>

class Interaction
{
public:
	Interaction() = delete;
	Interaction(const std::string &text, const std::function<void()> callback);
	~Interaction() = default;

public:
	void Execute();
	void Show() const;

private:
	std::string text;
	std::function<void()> callback;
};