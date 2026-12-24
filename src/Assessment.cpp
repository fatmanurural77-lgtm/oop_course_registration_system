/*
 * Dosya    : Assessment.cpp
 * Yazar    : Ece Tosun
 * Tarih    : 24.12.2026
 * Açıklama : Assessment sınıfının gerçeklemesi. Ad ve ağırlığı tutar,
 *            not doğrulamayı tüm değerlendirme türleri için tek bir yerde
 *            yapar ve varsayılan geçme kontrolünü sağlar.
 */

#include "Assessment.h"
#include <sstream>
#include <stdexcept>

Assessment::Assessment(const std::string& name, double weight)
    : name(name), weight(weight) {
    if (weight <= 0) {
        throw std::invalid_argument("Assessment weight must be greater than 0.");
    }
}

const std::string& Assessment::getName() const {
    return name;
}

double Assessment::getWeight() const {
    return weight;
}


void Assessment::validateScore(double score) const {
    if (score < 0.0 || score > getMaxScore()) {
        std::ostringstream message;
        message << "Score for " << name << " must be between 0 and " << getMaxScore() << ".";
        throw std::invalid_argument(message.str());
    }
}

bool Assessment::isPassing(double) const {
    return true;
}