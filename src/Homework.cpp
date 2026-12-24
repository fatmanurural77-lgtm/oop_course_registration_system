/*
 * Dosya   : Homework.cpp
 * Yazar   : Ece Tosun
 * Tarih   : 24.12.2026
 * Açıklama: Homework sınıfının kurucu, getMaxScore ve contribution
 *           metotlarının uygulama dosyası.
 */
#include "Homework.h"
#include <stdexcept>

Homework::Homework(const std::string& name, double weight, double maxScore)
    : Assessment(name, weight), maxScore(maxScore) {
    if (maxScore <= 0.0) {
        throw std::invalid_argument("Homework maxScore must be greater than 0.");
    }
}

double Homework::getMaxScore() {
    return maxScore;
}

double Homework::contribution(double score) {
    validateScore(score);
	return getWeight() * (score / maxScore);
}