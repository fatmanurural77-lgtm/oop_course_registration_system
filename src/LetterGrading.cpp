/*
 * Dosya   : LetterGrading.cpp
 * Yazar   : Ece Tosun
 * Tarih   : 24.12.2026
 * Açıklama: LetterGrading sınıfının letterFor metodunun uygulama dosyası.
 *           Ortalama ve geçme durumuna göre harf notu döndürür.
 */
#include "LetterGrading.h"

std::string LetterGrading::letterFor(double average, bool passed) const {
    if (!passed) {
        return "FF";
    }

    if (average >= 90.0) return "AA";
    if (average >= 85.0) return "BA";
    if (average >= 80.0) return "BB";
    if (average >= 75.0) return "CB";
    if (average >= 70.0) return "CC";
    if (average >= 65.0) return "DC";
    if (average >= 60.0) return "DD";
    if (average >= 50.0) return "FD";
    return "FF";
}