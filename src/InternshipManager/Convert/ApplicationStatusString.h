#pragma once

#include <string_view>

#include "ApplicationStatus.h"

namespace Convert
{
    /* InternshipApplicationStatus -> string_view */
    constexpr std::string_view ApplicationStatusToString(InternshipApplicationStatus status) noexcept
    {
        switch (status)
        {
        case InternshipApplicationStatus::APPLICATION_PENDING:
            return "BASVURU_BEKLIYOR";
        case InternshipApplicationStatus::APPLICATION_RETURNED:
            return "BASVURU_IADE";
        case InternshipApplicationStatus::APPLICATION_APPROVED:
            return "BASVURU_ONAYLANDI";
        case InternshipApplicationStatus::ENDING_PENDING:
            return "SONLANDIRMA_BEKLIYOR";
        case InternshipApplicationStatus::ENDING_APPROVED:
            return "SONLANDIRMA_ONAYLANDI";
        case InternshipApplicationStatus::ENDING_RETURNED:
            return "SONLANDIRMA_IADE";
        case InternshipApplicationStatus::REVIEWED:
            return "STAJ_DEGERLENDIRILDI";
        default:
            return "BILINMIYOR";
        }
    }
}