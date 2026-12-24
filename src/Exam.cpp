/*
 * Dosya   : Exam.cpp
 * Yazar   : Ece Tosun
 * Tarih   : 24.12.2026
 * Açıklama: Exam sınıfının kurucu, getMaxScore, contribution ve isPassing
 *           metotlarının uygulama dosyası.
 */
#include "Exam.h"
#include <stdexcept>

Exam::Exam(const std::string& name, double weight, double minScore)
    : Assessment(name, weight), minScore(minScore) {
    if (minScore < 0.0 || minScore > 100.0) {
        throw std::invalid_argument("Exam minScore must be between 0 and 100.");
    }
}

double Exam::getMaxScore() const {
    return 100.0;
}

double Exam::contribution(double score) const {
    validateScore(score);
    return score * getWeight();
}

bool Exam::isPassing(double score) const {
    validateScore(score);
    return score >= minScore;
}