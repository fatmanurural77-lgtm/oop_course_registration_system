
  //Dosya : Homework.h
   //Yazar   : Ece Tosun
  //Tarih   : 20.12.2026
  //Açıklama: Assessment sınıfından türeyen ödev değerlendirme sınıfı.
   // Maksimum puanı tutar; maksimum puan ve nota katkı
   // metotlarını uygular.
#pragma once
#include  "Assessment.h"
#include<string>
#include<stedexcept>
class Homework : public Assessment {
private:
	double maxScore;
public:
	Homework(const std::string& name, double weight, double maxScore);
	: Assessment(name, weight), maxScore(maxScore) {
		if (maxScore <= 0) {
			throw std::invalid_argument("Homework max score must be greater than 0.");
		}
	}
	double getMaxScore()const override;
	double contribution(double score)const override;



};