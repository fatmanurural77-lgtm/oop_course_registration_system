/*
 * Dosya    : Exam.h
 * Yazar    : Ece Tosun
 * Tarih    : 20.12.2026
 * Açıklama : Assessment sınıfından türeyen, 100 üzerinden notlandırılan
 *            sınav sınıfı. Dersi geçmek için gereken en düşük notu tutar.
 */

#pragma once
#include "Assessment.h"
#include<string>
class Exam : public Assessment {
private :
	double minScore;
public:
	Exam(const std::string& name, double weight, double minScore);

	double getMaxScore()const  override;
	double contribution(double score) const override;
	bool isPassing(double score) const override;


	



};
