
//Dosya: Assesment.h
//Yazar : Ece Tosun
// Tarih : 20.12.2026
//Acıklama:Degerlendirme türlerinin (Exam vb.) soyut temel sınıfı.
//         Ad ve agırlıgı tutar;dogrulama ve gecme kontrolunu saglar,
//         maksimum puan ile katkı hesabını alt sınıflara bırakır.
#pragma once
#include <stdio.h>
#include <string>


class Assessment  {
private:
	std::string name;
	double weight;
public:
	Assessment (const std::string& name,double weight)
		:name(name),weight(weight){ }
	
		virtual ~Assessment()= default;
		const std::string& getName()const;
		double getWeight() const;
	virtual double getMaxScore() const = 0;
	virtual void validateScore(double score) const = 0;
	virtual double contribution(double score) const = 0;
	virtual bool isPassing( double score) const;
	




};