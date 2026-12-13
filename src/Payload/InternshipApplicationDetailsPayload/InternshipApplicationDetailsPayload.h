#pragma once

#include "Payload.h"

#include "Types.h"

class InternshipApplicationDetailsPayload : public Payload
{
public:
    InternshipApplicationDetailsPayload(InternshipId applicationId);

public:
    InternshipId GetApplicationId() const { return applicationId; }

private:
    InternshipId applicationId;
};