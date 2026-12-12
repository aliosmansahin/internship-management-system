#pragma once

enum class InternshipManagerErrorCodes
{
    UNAUTHORIZED,                  // Boyle bir oturum bulunamadi.
    CALCULATED_DAYS_UNEVEN,        // Hesaplanan gun ile talep edilen gun sayisi uyusmuyor.
    DEGREE_NOT_FINISHED,           // Ogrneci 4 yillik egitimini tamamlamamis.
    MINIMUM_10_DAYS_UNMET,         // En az 10 gunluk sure doldurulmamis.
    SAME_COMPANY_40_DAYS_EXCEEDED, // Ayni is yerinde maximum olan 40 gunluk sure gecilmis.
    RND_COMPANY_60_DAYS_EXCEEDED,  // AR-GE kurumlarinda maximum 60 gunluk sure gecilmis.
    MIN_20_DAYS_NOTICE_UNMET,      // Basvuru baslangıctan en az 20 gun önce yapılmamis.
    INVALID_DATE_RANGE,            // Girilen tarih araligi gecersiz
    NOTFOUND404,                   // Istek bulunamamistir.
};

enum class InternshipManagerWarningCodes
{
    TERM_TIME_INTERNSHIP_DETECTED, // Ogrenci staji tatil disinda veya istisnasiz olabilecek bir surecte olusturdu.
    MAXIMUM_60_DAYS_EXCEEDED,      // En cok 60 gun olan zorunlu staj suresi gecilmis.
    MISSING_QUALIFIED_ENGINEER,    // Kurumda uygun muhendislik personeli bulunmuyor.
};