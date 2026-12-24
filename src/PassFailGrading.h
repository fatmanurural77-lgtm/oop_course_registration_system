/*
* Dosya    : PassFailGrading.h
* Yazar    : Ece Tosun
* Tarih    : 20.12.2026
* Açıklama : GradingPolicy sınıfından türeyen geçti/kaldı notlandırma politikası.
*           Ortalama ve geçme durumuna göre sonuç bilgisini (PASS/FAIL) döndürür.
*/

#pragma once
#include<string>
#include"GradingPolicy.h"
class PassFailGrading : public GradingPolicy {
public:
	std::string letterFor(double average, bool passed) const override;
};