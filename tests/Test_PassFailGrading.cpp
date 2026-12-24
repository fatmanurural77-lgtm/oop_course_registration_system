/*
 * Dosya   : PassFailGradingTest.cpp
 * Yazar   : Ece Tosun
 * Tarih   : 24.12.2026
 * Açıklama: PassFailGrading sınıfının YT/YZ eşik değerleri,
 *           passed == false davranışı ve polimorfizm testleri.
 */
#include <iostream>
#include <string>

#include "GradingPolicy.h"
#include "PassFailGrading.h"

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
    const PassFailGrading grading;

    // 1. passed == true ve average >= 60.0 -> YT
    check(grading.letterFor(105.0, true) == "YT", "passed == true, avg 105.0 (bonuslu) -> YT");
    check(grading.letterFor(85.0, true) == "YT", "passed == true, avg 85.0 -> YT");
    check(grading.letterFor(60.0, true) == "YT", "passed == true, avg 60.0 (sinir) -> YT");

    // 2. passed == true ancak average < 60.0 -> YZ
    check(grading.letterFor(59.9, true) == "YZ", "passed == true, avg 59.9 (sinir) -> YZ");
    check(grading.letterFor(0.0, true) == "YZ", "passed == true, avg 0.0 -> YZ");

    // 3. passed == false durumunda ortalamadan bagimsiz -> YZ
    check(grading.letterFor(95.0, false) == "YZ", "passed == false, avg 95.0 -> YZ");
    check(grading.letterFor(60.0, false) == "YZ", "passed == false, avg 60.0 (sinir) -> YZ");
    check(grading.letterFor(40.0, false) == "YZ", "passed == false, avg 40.0 -> YZ");

    // 4. Polimorfizm ve sanal destructor testi
    const GradingPolicy* policyPtr = &grading;
    check(policyPtr->letterFor(75.0, true) == "YT", "GradingPolicy* (avg 75.0, true) -> YT");
    check(policyPtr->letterFor(59.9, true) == "YZ", "GradingPolicy* (avg 59.9, true) -> YZ");
    check(policyPtr->letterFor(80.0, false) == "YZ", "GradingPolicy* (avg 80.0, false) -> YZ");

    GradingPolicy* dynPolicy = new PassFailGrading();
    check(dynPolicy->letterFor(60.0, true) == "YT", "Dinamik PassFailGrading (60.0, true) -> YT");
    delete dynPolicy;

    std::cout << "\nSonuc: " << passedTests << " gecti, " << failedTests << " kaldi.\n";
    return failedTests == 0 ? 0 : 1;
}