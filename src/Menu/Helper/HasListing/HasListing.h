#pragma once

#include <functional>
#include <vector>
#include <string>

#include "Menu.h"

template <typename ListType, typename ErrorType>
class HasListing : public virtual Menu
{
    using GetterCallback = std::function<std::vector<ListType>()>;
    using FailureCallback = std::function<void(ErrorType)>;
    using InteractionActionCallback = std::function<void(ListType)>;
    using InteractionLabelCallback = std::function<std::string(ListType)>;

public:
    /* Those methods are called before StartHasListing */
    void SetGetterCallback(GetterCallback getterCallback)
    {
        this->getterCallback = std::move(getterCallback);
    }

    void OnFailure(FailureCallback failureCallback)
    {
        this->failureCallback = std::move(failureCallback);
    }

    void SetInteractionLabelCallback(InteractionLabelCallback interactionLabelCallback)
    {
        this->interactionLabelCallback = std::move(interactionLabelCallback);
    }

    /* Runs for all interactions what comes from the list */
    void SetInteractionActionCallback(InteractionActionCallback interactionActionCallback)
    {
        this->interactionActionCallback = std::move(interactionActionCallback);
    }

    void StartHasListing()
    {
        /* Prepare the interaction group initially so it it fails, we can easily return right there */
        auto listGroup = interactionManager->MakeInteractionGroup("list");

        interactionManager->UseNextGroup("list");

        try
        {
            data = getterCallback();
        }
        catch (ErrorType error)
        {
            return failureCallback(error);
        }

        for (const auto &item : data)
        {
            listGroup->AddInteraction(interactionLabelCallback(item),
                                      [&, item]()
                                      { interactionActionCallback(item); });
        }
    }

    bool IsListEmpty() const { return data.empty(); }

private:
    GetterCallback getterCallback;
    FailureCallback failureCallback;
    InteractionActionCallback interactionActionCallback;
    InteractionLabelCallback interactionLabelCallback;

    std::vector<ListType> data; // A list of data with given typed
};
