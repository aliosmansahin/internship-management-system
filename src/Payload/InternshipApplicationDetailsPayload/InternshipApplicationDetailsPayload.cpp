#include "InternshipApplicationDetailsPayload.h"

InternshipApplicationDetailsPayload::InternshipApplicationDetailsPayload(InternshipId applicationId)
    : Payload()
{
    this->applicationId = applicationId;
}
