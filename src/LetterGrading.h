/*
 * Dosya    : LetterGrading.h
 * Yazar    : Ece Tosun
 * Tarih    : 20.12.2026
 * Açıklama : GradingPolicy sınıfından türeyen harf notu politikası.
 *            Ortalama ve geçme durumuna göre harf notu (AA, BA vb.) döndürür.
 */
#pragma once
#include <string>
#include "GradingPolicy.h"

class LetterGrading : public GradingPolicy {
public:
    std::string letterFor(double average, bool passed) const override;
};