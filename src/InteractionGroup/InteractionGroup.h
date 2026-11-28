#pragma once

#include <vector>

#include <memory>
#include "Interaction.h"

class InteractionGroup
{
public:
    InteractionGroup() = default;
    ~InteractionGroup() = default;

public:
    void AddInteraction(const std::string &text, const std::function<void()> callback);
    void Reset(bool hasBackInteraction = true); // Clears and pushes back - exit interactions

public:
    void Interact();
    void ShowInteractions() const;

public:
    bool HasInteractions() const { return !interactions.empty(); }

private:
    std::vector<std::shared_ptr<Interaction>> interactions;
};