#pragma once

#include "Payload.h"

class InternshipApplicationDetailsPayload : public Payload
{
public:
    InternshipApplicationDetailsPayload(unsigned long long applicationId);

public:
    unsigned long long GetApplicationId() const { return applicationId; }

private:
    unsigned long long applicationId;
};