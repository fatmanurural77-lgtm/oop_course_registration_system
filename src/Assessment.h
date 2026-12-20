
//Dosya: Assesment.h
//Yazar : Ece Tosun
// Tarih : 20.12.2026
//Acıklama:Degerlendirme türlerinin (Exam vb.) soyut temel sınıfı.
//         Ad ve agırlıgı tutar;dogrulama ve gecme kontrolunu saglar,
//         maksimum puan ile katkı hesabını alt sınıflara bırakır.
#pragma once
#include <stdio.h>
#include <string>
using namespace std;

class Assessment  {
private:
	string name;
	double weight;
public:
	Assessment (const string& name,double weight)
		:name(name),weight(weight){ }
	
		virtual ~Assessment()= default;

	double getWeight() const { return weight; }
	virtual double getMaxScore() = 0;
	virtual void validateScore(double score);
	virtual double contribution(double score) = 0;
	virtual bool isPassing( double score);





};