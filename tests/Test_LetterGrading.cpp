/*
 * Dosya   : LetterGradingTest.cpp
 * Yazar   : Ece Tosun
 * Tarih   : 24.12.2026
 * Açıklama: LetterGrading sınıfının harf notu sınır değerleri,
 *           passed == false davranışı ve polimorfizm testleri.
 */
#include <iostream>
#include <string>

#include "GradingPolicy.h"
#include "LetterGrading.h"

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

int main() {
    const LetterGrading grading;

    // 1. passed == false durumunda ortalamadan bagimsiz FF testi
    check(grading.letterFor(95.0, false) == "FF", "passed == false, avg 95.0 -> FF");
    check(grading.letterFor(90.0, false) == "FF", "passed == false, avg 90.0 -> FF");
    check(grading.letterFor(50.0, false) == "FF", "passed == false, avg 50.0 -> FF");

    // 2. Harf notu aralik ve sinir deger testleri (passed == true)
    check(grading.letterFor(105.0, true) == "AA", "avg 105.0 (bonuslu) -> AA");
    check(grading.letterFor(95.0, true) == "AA", "avg 95.0 -> AA");
    check(grading.letterFor(90.0, true) == "AA", "avg 90.0 (sinir) -> AA");

    check(grading.letterFor(89.9, true) == "BA", "avg 89.9 -> BA");
    check(grading.letterFor(85.0, true) == "BA", "avg 85.0 (sinir) -> BA");

    check(grading.letterFor(84.9, true) == "BB", "avg 84.9 -> BB");
    check(grading.letterFor(80.0, true) == "BB", "avg 80.0 (sinir) -> BB");

    check(grading.letterFor(79.9, true) == "CB", "avg 79.9 -> CB");
    check(grading.letterFor(75.0, true) == "CB", "avg 75.0 (sinir) -> CB");

    check(grading.letterFor(74.9, true) == "CC", "avg 74.9 -> CC");
    check(grading.letterFor(70.0, true) == "CC", "avg 70.0 (sinir) -> CC");

    check(grading.letterFor(69.9, true) == "DC", "avg 69.9 -> DC");
    check(grading.letterFor(65.0, true) == "DC", "avg 65.0 (sinir) -> DC");

    check(grading.letterFor(64.9, true) == "DD", "avg 64.9 -> DD");
    check(grading.letterFor(60.0, true) == "DD", "avg 60.0 (sinir) -> DD");

    check(grading.letterFor(59.9, true) == "FD", "avg 59.9 -> FD");
    check(grading.letterFor(50.0, true) == "FD", "avg 50.0 (sinir) -> FD");

    check(grading.letterFor(49.9, true) == "FF", "avg 49.9 -> FF");
    check(grading.letterFor(0.0, true) == "FF", "avg 0.0 -> FF");

    // 3. Polimorfizm ve sanal destructor testi
    const GradingPolicy* policyPtr = &grading;
    check(policyPtr->letterFor(92.0, true) == "AA", "GradingPolicy* -> AA");
    check(policyPtr->letterFor(88.0, false) == "FF", "GradingPolicy* (passed == false) -> FF");

    GradingPolicy* dynPolicy = new LetterGrading();
    check(dynPolicy->letterFor(75.0, true) == "CB", "Dinamik LetterGrading -> CB");
    delete dynPolicy;

    std::cout << "\nSonuc: " << passedTests << " gecti, " << failedTests << " kaldi.\n";
    return failedTests == 0 ? 0 : 1;
}