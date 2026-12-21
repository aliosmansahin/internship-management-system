#pragma once

#include <string_view>

#include "TestCodes.h"

namespace Convert {
    /* InternshipManagerErrorCodes -> string_view */
    constexpr std::string_view ErrorCodeToString(InternshipManagerErrorCodes error) noexcept
    {
        switch (error)
        {
            /* General */
        case InternshipManagerErrorCodes::UNAUTHORIZED:
            return "Boyle bir oturum bulunamadi.";
        case InternshipManagerErrorCodes::NOTFOUND404:
            return "Boyle bir istek bulunamadi.";
        case InternshipManagerErrorCodes::BAD_INPUT:
            return "Inputlar gecersiz";

            /* Internship Application */
        case InternshipManagerErrorCodes::CALCULATED_DAYS_UNEVEN:
            return "Hesaplanan gun ile talep edilen gun sayisi ayni degildir.";
        case InternshipManagerErrorCodes::DEGREE_NOT_FINISHED:
            return "Ogrenci 2 yillik egitimini bitirmemistir.";
        case InternshipManagerErrorCodes::MINIMUM_10_DAYS_UNMET:
            return "En az 10 gunluk olan staj suresi doldurulmamistir.";
        case InternshipManagerErrorCodes::SAME_COMPANY_40_DAYS_EXCEEDED:
            return "Ayni is yerinde maksimum olan 40 gunluk staj suresi gecilmistir.";
        case InternshipManagerErrorCodes::RND_COMPANY_60_DAYS_EXCEEDED:
            return "AR-GE kurumlarinda izin verilen maksimum 60 gunluk staj suresi gecilmistir.";
        case InternshipManagerErrorCodes::MIN_20_DAYS_NOTICE_UNMET:
            return "Staj basvurusu stajin baslangicindan en az 20 gun once yapilmamistir.";
        case InternshipManagerErrorCodes::INVALID_DATE_RANGE:
            return "Girilen tarih araligi gecersizdir.";

            // Strings for field emptiness
        case InternshipManagerErrorCodes::EMPTY_FIRM_NAME:
            return "Firma adi bos";
        case InternshipManagerErrorCodes::EMPTY_FIRM_ADDRESS:
            return "Firma adresi bos";
        case InternshipManagerErrorCodes::EMPTY_SERVICE_FIELD:
            return "Hizmet alani bos";
        case InternshipManagerErrorCodes::EMPTY_EMAIL:
            return "Firma e-posta adresi bos";
        case InternshipManagerErrorCodes::EMPTY_PHONE_NUMBER:
            return "Telefon numarasi bos";

            /* Internship Termination */
        case InternshipManagerErrorCodes::INTERNSHIP_BOOK_NOT_SUBMITTED:
            return "Staj defteri teslim edilmemistir.";
        case InternshipManagerErrorCodes::ENGINEER_DOC_NOT_SUBMITTED:
            return "Muhendis belgesi teslim edilmemistir.";
        case InternshipManagerErrorCodes::SIGNATURES_INCOMPLETE:
            return "Gerekli imzalar tamamlanmamistir.";
        case InternshipManagerErrorCodes::INSURANCE_NOT_ELIGIBLE:
            return "Sigorta durumu staj icin uygun degildir.";

        default:
            return "Bilinmeyen hata";
        }
    }

    /* InternshipManagerWarningCodes -> string_view */
    constexpr std::string_view WarningCodeToString(InternshipManagerWarningCodes warning) noexcept
    {
        switch (warning)
        {
            /* Internship Application */
        case InternshipManagerWarningCodes::TERM_TIME_INTERNSHIP_DETECTED:
            return "Girilen tarih araligi tatil doneminde degildir veya istisnai olmayabilir.";
        case InternshipManagerWarningCodes::MAXIMUM_60_DAYS_EXCEEDED:
            return "En cok 60 gun olan zorunlu staj suresi gecilmistir.";
        case InternshipManagerWarningCodes::MISSING_QUALIFIED_ENGINEER:
            return "Secili kurumda yetkili muhendis personeli calismamaktadir.";

            // Strings for field emptiness
        case InternshipManagerWarningCodes::EMPTY_WEBSITE:
            return "Firma web sitesi bos";
        case InternshipManagerWarningCodes::EMPTY_AUTHORIZED_PERSON_FULLNAME:
            return "Yetkili kisi ad soyadi bos";
        case InternshipManagerWarningCodes::EMPTY_AUTHORIZED_PERSON_DUTY:
            return "Yetkili kisi gorevi bos";
        case InternshipManagerWarningCodes::EMPTY_AUTHORIZED_PERSON_EMAIL:
            return "Yetkili kisi e-posta adresi bos";
        case InternshipManagerWarningCodes::EMPTY_AUTHORIZED_PERSON_TITLE:
            return "Yetkili kisi unvani bos";
        case InternshipManagerWarningCodes::INVALID_INTERNSHIP_START:
            return "Staj baslangic tarihi gecersiz veya bos";
        case InternshipManagerWarningCodes::INVALID_INTERNSHIP_END:
            return "Staj bitis tarihi gecersiz veya bos";
        case InternshipManagerWarningCodes::INVALID_REQUESTED_DAYS:
            return "Talep edilen staj gun sayisi gecersiz (<= 0)";

            /* Internship Termination */
        case InternshipManagerWarningCodes::NOT_EQUAL_INTERNSHIP_DAYS:
            return "Yapilan staj gunu basvuruda belirtilen gun ile ayni degildir.";

        default:
            return "Bilinmeyen uyari";
        }
    }
}