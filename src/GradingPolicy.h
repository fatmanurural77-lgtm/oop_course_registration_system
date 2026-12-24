
  //Dosya   : GradingPolicy.h
  //Yazar   : Ece Tosun
  //Tarih   : 24.12.2026
 // Açıklama: Notlandırma politikaları (LetterGrading, PassFailGrading vb.)
  // için soyut temel sınıf. Ortalama ve geçme durumuna göre
    // harf/sonuç notunu döndüren saf sanal metodu tanımlar.
 
#pragma once
#include<string>
class GradingPolicy {
public:
	virtual ~GradingPolicy() = default;
	virtual std::string letterFor(double average, bool passed) const = 0;
};