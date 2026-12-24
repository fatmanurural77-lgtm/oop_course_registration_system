/*
 * Dosya   : Project.cpp
 * Yazar   : Ece Tosun
 * Tarih   : 24.12.2026
 * Açıklama: Project sınıfının kurucu, getMaxScore ve contribution
 *           metotlarının uygulama dosyası.
 */
#include "Project.h"
#include <stdexcept>

Project::Project(const std::string& name, double weight, double bonusLimit)
    : Assessment(name, weight), bonusLimit(bonusLimit) {
    if (bonusLimit < 0.0) {
        throw std::invalid_argument("Project bonusLimit cannot be negative.");
    }
}

double Project::getMaxScore() const {
    return 100.0 + bonusLimit;
}

double Project::contribution(double score) const {
    validateScore(score);
    return score * getWeight();
}