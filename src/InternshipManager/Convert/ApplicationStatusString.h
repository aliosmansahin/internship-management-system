#pragma once

#include <string_view>
#include <stdexcept>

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

    constexpr InternshipApplicationStatus StringToApplicationStatus(std::string_view statusStr)
    {
        if (statusStr == "BASVURU_BEKLIYOR")
            return InternshipApplicationStatus::APPLICATION_PENDING;
        else if (statusStr == "BASVURU_IADE")
            return InternshipApplicationStatus::APPLICATION_RETURNED;
        else if (statusStr == "BASVURU_ONAYLANDI")
            return InternshipApplicationStatus::APPLICATION_APPROVED;
        else if (statusStr == "SONLANDIRMA_BEKLIYOR")
            return InternshipApplicationStatus::ENDING_PENDING;
        else if (statusStr == "SONLANDIRMA_IADE")
            return InternshipApplicationStatus::ENDING_RETURNED;
        else if (statusStr == "SONLANDIRMA_ONAYLANDI")
            return InternshipApplicationStatus::ENDING_APPROVED;
        else if (statusStr == "STAJ_DEGERLENDIRILDI")
            return InternshipApplicationStatus::REVIEWED;
        else
            throw std::invalid_argument("Invalid application status");
    }
}