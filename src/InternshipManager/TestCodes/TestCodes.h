#pragma once

enum class InternshipManagerErrorCodes
{
    /* General */
    UNAUTHORIZED, // Boyle bir oturum bulunamadi.
    NOTFOUND404,  // Istek bulunamamistir.
    BAD_INPUT,    // Inputlar gecersiz

    /* Internship Application */
    CALCULATED_DAYS_UNEVEN,        // Hesaplanan gun ile talep edilen gun sayisi uyusmuyor.
    DEGREE_NOT_FINISHED,           // Ogrneci 2 yillik egitimini tamamlamamis.
    MINIMUM_10_DAYS_UNMET,         // En az 10 gunluk sure doldurulmamis.
    SAME_COMPANY_40_DAYS_EXCEEDED, // Ayni is yerinde maximum olan 40 gunluk sure gecilmis.
    RND_COMPANY_60_DAYS_EXCEEDED,  // AR-GE kurumlarinda maximum 60 gunluk sure gecilmis.
    MIN_20_DAYS_NOTICE_UNMET,      // Basvuru baslangıctan en az 20 gun önce yapılmamis.
    INVALID_DATE_RANGE,            // Girilen tarih araligi gecersiz

    // Emptiness for fields
    EMPTY_FIRM_NAME,                  // Firma adı boş
    EMPTY_FIRM_ADDRESS,               // Firma adresi boş
    EMPTY_SERVICE_FIELD,              // Hizmet alanı boş
    EMPTY_EMAIL,                      // Firma e-posta adresi boş
    EMPTY_WEBSITE,                    // Firma web sitesi boş
    EMPTY_PHONE_NUMBER,               // Telefon numarası boş

    /* Internship Termination */
    INTERNSHIP_BOOK_NOT_SUBMITTED, // Staj defteri teslim edilmemis.
    ENGINEER_DOC_NOT_SUBMITTED,    // Muhendis belgesi teslim edilmemis.
    SIGNATURES_INCOMPLETE,         // Gerekli imzalar tamamlanmamis.
    INSURANCE_NOT_ELIGIBLE,        // Sigorta durumu staj icin uygun degil.
};

enum class InternshipManagerWarningCodes
{
    /* Internship Application */
    TERM_TIME_INTERNSHIP_DETECTED, // Ogrenci staji tatil disinda veya istisnasiz olabilecek bir surecte olusturdu.
    MAXIMUM_60_DAYS_EXCEEDED,      // En cok 60 gun olan zorunlu staj suresi gecilmis.
    MISSING_QUALIFIED_ENGINEER,    // Kurumda uygun muhendislik personeli bulunmuyor.

    // Emptiness for fields
    EMPTY_AUTHORIZED_PERSON_FULLNAME, // Yetkili kişi ad soyadı boş
    EMPTY_AUTHORIZED_PERSON_DUTY,     // Yetkili kişi görevi boş
    EMPTY_AUTHORIZED_PERSON_EMAIL,    // Yetkili kişi e-posta adresi boş
    EMPTY_AUTHORIZED_PERSON_TITLE,    // Yetkili kişi ünvanı boş
    INVALID_INTERNSHIP_START,         // Staj başlangıç tarihi geçersiz veya boş
    INVALID_INTERNSHIP_END,           // Staj bitiş tarihi geçersiz veya boş
    INVALID_REQUESTED_DAYS,           // Talep edilen staj gün sayısı geçersiz (<= 0)

    /* Internship Termination */
    NOT_EQUAL_INTERNSHIP_DAYS, // Yapılan staj günü başvuruda belirtilen günle aynı değil

};