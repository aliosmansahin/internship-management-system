#pragma once

#include <memory>

#include "Payload.h"

/*
    This interface is for menu manager to use every type of HasPayload<>
*/

class IHasPayload
{
protected:
    virtual ~IHasPayload() = default;
    virtual void SetPayload(std::shared_ptr<Payload> payload) = 0;

public:
    friend class MenuManager;
};