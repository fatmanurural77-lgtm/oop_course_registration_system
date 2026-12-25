/*
 * Dosya   : PassFailGrading.cpp
 * Yazar   : Ece Tosun
 * Tarih   : 24.12.2026
 * Açıklama: PassFailGrading sınıfının letterFor metodunun uygulama dosyası.
 *           Geçme durumuna göre PASS/FAIL sonucunu döndürür.
 */
#include "PassFailGrading.h"

std::string PassFailGrading::letterFor(double average, bool passed) const {
    return (passed && average >= 60.0) ? "YT" : "YZ";
}