/*
 * Dosya   : Assessment.cpp
 * Yazar   : Ece Tosun
 * Tarih   : 24.12.2026
 * Açıklama: Assessment sınıfının validateScore ve isPassing metotlarının
 *           uygulama dosyası.
 */
#include "Assessment.h"
#include <stdexcept>

void Assessment::validateScore(double score) const {
    if (score < 0.0 || score > getMaxScore()) {
        throw std::out_of_range("Score out of valid range for " + name);
    }
}

bool Assessment::isPassing(double score) const {
    validateScore(score);
    return true;
}
