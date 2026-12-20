/*
 * Dosya   : Enrollment.h
 * Yazar   : Esma Eylul Kayikci
 * Tarih   : 20.12.2026
 * Açıklama: Bir ogrencinin bir derse kaydini temsil eden Enrollment sinifinin
 *			 tanimi. Degerlendirme notlarini, ortalamayi ve harf notunu tutar.
 *			 Not kaydi ve ortalama hesaplama islemlerini saglar.
 */

#ifndef ENROLLMENT_H
#define ENROLLMENT_H

#include <vector>
#include <string>

class Student;
class Assessment;

class Enrollment
{
private:
	Student* student;
	std::vector<double> scores;
	double average;
	std::string letterGrade;

public:
	Enrollment(Student* s);
	~Enrollment();

	Student* getStudent() const;
	const std::vector<double>& getScores() const;
	double getAverage() const;
	const std::string& getLetterGrade() const;

	void initScores(int count);
	void setScore(int index, double score);
	double calculateAverage(const std::vector<Assessment*>& assessments);
	void setLetterGrade(const std::string& g);
};

#endif // ENROLLMENT_H
