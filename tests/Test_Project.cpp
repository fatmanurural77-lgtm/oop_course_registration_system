/*
 * Dosya   : ProjectTest.cpp
 * Yazar   : Ece Tosun
 * Tarih   : 24.12.2026
 * Açıklama: Project sınıfının kurucu doğrulama, getter, getMaxScore,
 *           contribution ve polimorfizm testleri.
 */
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

#include "Assessment.h"
#include "Project.h"

static int passedTests = 0;
static int failedTests = 0;

static void check(bool condition, const std::string& testName) {
    if (condition) {
        std::cout << "[PASS] " << testName << '\n';
        ++passedTests;
    }
    else {
        std::cout << "[FAIL] " << testName << '\n';
        ++failedTests;
    }
}

static bool approxEqual(double a, double b, double eps = 1e-9) {
    return std::fabs(a - b) < eps;
}

template <typename ExceptionType, typename Func>
static void checkThrows(Func fn, const std::string& testName) {
    try {
        fn();
        check(false, testName + " (beklenen hata firlatilmadi)");
    }
    catch (const ExceptionType&) {
        check(true, testName);
    }
    catch (...) {
        check(false, testName + " (farkli turde hata firlatildi)");
    }
}

int main() {
    // 1. Temel getter ve const nesne testleri
    const Project p1("Term Project", 30.0, 15.0);
    check(p1.getName() == "Term Project", "getName");
    check(approxEqual(p1.getWeight(), 30.0), "getWeight");
    check(approxEqual(p1.getMaxScore(), 115.0), "getMaxScore == 115.0 (100 + bonus)");

    // 2. contribution testleri (getWeight() * score / 100.0)
    check(approxEqual(p1.contribution(0.0), 0.0), "contribution(0.0) == 0.0");
    check(approxEqual(p1.contribution(80.0), 24.0), "contribution(80.0) == 24.0");
    check(approxEqual(p1.contribution(100.0), 30.0), "contribution(100.0) == 30.0");
    check(approxEqual(p1.contribution(115.0), 34.5), "contribution(115.0 bonuslu) == 34.5");

    // 3. Gecerli bonusLimit == 0.0 sinir degeri testi
    const Project pZeroBonus("Mini Project", 25.0, 0.0);
    check(approxEqual(pZeroBonus.getMaxScore(), 100.0), "bonusLimit == 0.0 icin getMaxScore == 100.0");
    check(approxEqual(pZeroBonus.contribution(60.0), 15.0), "Mini Project contribution(60.0) == 15.0");

    // 4. Kurucu hata testleri
    checkThrows<std::invalid_argument>(
        []() { Project("Bad", 30.0, -0.1); },
        "bonusLimit < 0.0 ise invalid_argument (sinir)"
    );
    checkThrows<std::invalid_argument>(
        []() { Project("Bad", 30.0, -10.0); },
        "bonusLimit negatif ise invalid_argument"
    );
    checkThrows<std::invalid_argument>(
        []() { Project("Bad", 0.0, 10.0); },
        "weight == 0.0 ise invalid_argument (Assessment)"
    );

    // 5. Polimorfizm ve sanal destructor testi
    const Assessment* basePtr = &p1;
    check(approxEqual(basePtr->getMaxScore(), 115.0), "Assessment* -> getMaxScore");
    check(approxEqual(basePtr->contribution(80.0), 24.0), "Assessment* -> contribution");

    Assessment* dynProj = new Project("Dynamic Project", 40.0, 10.0);
    check(approxEqual(dynProj->getMaxScore(), 110.0), "Dinamik Project getMaxScore == 110.0");
    check(approxEqual(dynProj->contribution(110.0), 44.0), "Dinamik Project contribution(110.0) == 44.0");
    delete dynProj;

    std::cout << "\nSonuc: " << passedTests << " gecti, " << failedTests << " kaldi.\n";
    return failedTests == 0 ? 0 : 1;
}