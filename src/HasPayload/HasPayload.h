#pragma once

class MenuManager;

class HasPayload
{
public:
    virtual ~HasPayload() = default;

    friend class MenuManager;

private:
    void SetPayload(std::shared_ptr<Payload> payload)
    {
        this->payload = payload;
    }

protected:
    std::shared_ptr<Payload> GetPayload() const
    {
        return payload;
    }

private:
    std::shared_ptr<Payload> payload;
};