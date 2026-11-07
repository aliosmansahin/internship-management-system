#pragma once

#include "IHasPayload.h"

class MenuManager;

template <typename PayloadType>
class HasPayload : public IHasPayload
{
private:
    void SetPayload(std::shared_ptr<Payload> payload) override final
    {
        this->payload = payload;
    }

protected:
    std::shared_ptr<PayloadType> GetPayload() const
    {
        return std::static_pointer_cast<PayloadType>(payload);
    }

private:
    std::shared_ptr<Payload> payload;
};