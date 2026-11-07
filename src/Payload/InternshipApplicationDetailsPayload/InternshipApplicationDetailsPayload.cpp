#include "InternshipApplicationDetailsPayload.h"

InternshipApplicationDetailsPayload::InternshipApplicationDetailsPayload(unsigned long long applicationId)
    : Payload()
{
    this->applicationId = applicationId;
}
