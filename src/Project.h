
  //Dosya   : Project.h
  //Yazar   : Ece Tosun
  //Tarih   : 24.12.2026
  // Açıklama: Assessment sınıfından türeyen proje değerlendirme sınıfı.
  //Bonus puan limitini tutar; maksimum puan ve nota katkı
  // metotlarını uygular.
 
#pragma once
#include<string>
#include"Assessment.h"
class project : public Assessment {
private:
	double bonusLimit;
public:
	Project(const std::string& name, double weight, double bonusLimit);
	double getMaxScore()const override;
	double contribution(double score) const override;
};