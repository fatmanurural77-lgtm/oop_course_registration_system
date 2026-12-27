/*
 * Dosya   : ExamTest.cpp
 * Yazar   : Ece Tosun
 * Tarih   : 24.12.2026
 * Açıklama: Exam sınıfının kurucu doğrulama, getter, getMaxScore,
 *           contribution, isPassing ve polimorfizm testleri.
 */
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>

#include "Assessment.h"
#include "Exam.h"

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
    const Exam midterm("Midterm", 40.0, 50.0);
    check(midterm.getName() == "Midterm", "getName");
    check(approxEqual(midterm.getWeight(), 40.0), "getWeight");
    check(approxEqual(midterm.getMaxScore(), 100.0), "getMaxScore == 100.0");

    // 2. contribution testleri (getWeight() * score / 100.0)
    check(approxEqual(midterm.contribution(80.0), 32.0), "contribution(80.0) == 32.0");
    check(approxEqual(midterm.contribution(0.0), 0.0), "contribution(0.0) == 0.0");
    check(approxEqual(midterm.contribution(100.0), 40.0), "contribution(100.0) == 40.0");

    // 3. isPassing testleri (score >= minScore)
    check(midterm.isPassing(50.0), "isPassing(50.0) == true (sinir)");
    check(midterm.isPassing(75.0), "isPassing(75.0) == true");
    check(!midterm.isPassing(49.9), "isPassing(49.9) == false");

    // 4. Gecerli minScore sinir degerleri (0.0 ve 100.0)
    const Exam zeroMin("Quiz", 10.0, 0.0);
    check(zeroMin.isPassing(0.0), "minScore == 0.0 icin isPassing(0.0) == true");

    const Exam fullMin("Final", 50.0, 100.0);
    check(!fullMin.isPassing(99.9), "minScore == 100.0 icin isPassing(99.9) == false");
    check(fullMin.isPassing(100.0), "minScore == 100.0 icin isPassing(100.0) == true");
    check(approxEqual(fullMin.contribution(90.0), 45.0), "Final contribution(90.0) == 45.0");

    // 5. Kurucu hata testleri
    checkThrows<std::invalid_argument>(
        []() { Exam("Bad", 40.0, -0.1); },
        "minScore < 0.0 ise invalid_argument"
    );
    checkThrows<std::invalid_argument>(
        []() { Exam("Bad", 40.0, 100.1); },
        "minScore > 100.0 ise invalid_argument"
    );
    checkThrows<std::invalid_argument>(
        []() { Exam("Bad", 0.0, 50.0); },
        "weight == 0.0 ise invalid_argument (Assessment)"
    );

    // 6. Polimorfizm ve sanal destructor testi
    const Assessment* basePtr = &midterm;
    check(approxEqual(basePtr->getMaxScore(), 100.0), "Assessment* -> getMaxScore");
    check(approxEqual(basePtr->contribution(80.0), 32.0), "Assessment* -> contribution");
    check(basePtr->isPassing(50.0), "Assessment* -> isPassing(50.0) == true");
    check(!basePtr->isPassing(40.0), "Assessment* -> isPassing(40.0) == false");

    Assessment* dynExam = new Exam("Dynamic Final", 50.0, 60.0);
    check(approxEqual(dynExam->contribution(60.0), 30.0), "Dinamik Exam contribution(60.0) == 30.0");
    delete dynExam;

    std::cout << "\nSonuc: " << passedTests << " gecti, " << failedTests << " kaldi.\n";
    return failedTests == 0 ? 0 : 1;
}