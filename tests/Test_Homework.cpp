/*
 * Dosya   : HomeworkTest.cpp
 * Yazar   : Ece Tosun
 * Tarih   : 24.12.2026
 * Açıklama: Homework sınıfının kurucu doğrulama, getter, getMaxScore,
 *           contribution ve polimorfizm testleri.
 */
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

#include "Assessment.h"
#include "Homework.h"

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
    const Homework hw1("HW1", 20.0, 50.0);
    check(hw1.getName() == "HW1", "getName");
    check(approxEqual(hw1.getWeight(), 20.0), "getWeight");
    check(approxEqual(hw1.getMaxScore(), 50.0), "getMaxScore == 50.0");

    // 2. contribution testleri (getWeight() * (score / maxScore))
    check(approxEqual(hw1.contribution(0.0), 0.0), "contribution(0.0) == 0.0");
    check(approxEqual(hw1.contribution(25.0), 10.0), "contribution(25.0) == 10.0");
    check(approxEqual(hw1.contribution(50.0), 20.0), "contribution(50.0) == 20.0");

    // 3. Farkli maxScore ile ondalikli katki testi
    const Homework hw2("HW2", 15.0, 20.0);
    check(approxEqual(hw2.contribution(15.0), 11.25), "HW2 contribution(15.0/20.0) == 11.25");

    // 4. Kurucu hata testleri
    checkThrows<std::invalid_argument>(
        []() { Homework("Bad", 20.0, 0.0); },
        "maxScore == 0.0 ise invalid_argument"
    );
    checkThrows<std::invalid_argument>(
        []() { Homework("Bad", 20.0, -5.0); },
        "maxScore < 0.0 ise invalid_argument"
    );
    checkThrows<std::invalid_argument>(
        []() { Homework("Bad", 0.0, 50.0); },
        "weight == 0.0 ise invalid_argument (Assessment)"
    );

    // 5. Polimorfizm ve sanal destructor testi
    const Assessment* basePtr = &hw1;
    check(approxEqual(basePtr->getMaxScore(), 50.0), "Assessment* -> getMaxScore");
    check(approxEqual(basePtr->contribution(25.0), 10.0), "Assessment* -> contribution");

    Assessment* dynHw = new Homework("Dynamic HW", 10.0, 40.0);
    check(approxEqual(dynHw->contribution(30.0), 7.5), "Dinamik Homework contribution(30.0/40.0) == 7.5");
    delete dynHw;

    std::cout << "\nSonuc: " << passedTests << " gecti, " << failedTests << " kaldi.\n";
    return failedTests == 0 ? 0 : 1;
}