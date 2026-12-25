/*
 * Dosya   : AssessmentTest.cpp
 * Yazar   : Ece Tosun
 * Tarih   : 24.12.2026
 * Açıklama: Assessment, Exam, Homework ve Project sınıflarının birim
 *           testleri (kurucu doğrulama, getter, polimorfizm, puan
 *           doğrulama, katkı ve geçme kontrolleri).
 */
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <string>
#include <vector>

#include "Assessment.h"
#include "Exam.h"
#include "Homework.h"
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
    // 1. Exam testleri
    Exam midterm("Midterm", 40.0, 50.0);
    check(midterm.getName() == "Midterm", "Exam::getName");
    check(approxEqual(midterm.getWeight(), 40.0), "Exam::getWeight");
    check(approxEqual(midterm.getMaxScore(), 100.0), "Exam::getMaxScore");
    check(approxEqual(midterm.contribution(80.0), 32.0), "Exam::contribution(80)");
    check(midterm.isPassing(50.0), "Exam::isPassing(50) == true");
    check(!midterm.isPassing(49.9), "Exam::isPassing(49.9) == false");

    checkThrows<std::invalid_argument>([&]() { midterm.validateScore(-1.0); }, "Exam negatif puan");
    checkThrows<std::invalid_argument>([&]() { midterm.validateScore(101.0); }, "Exam 100 ustu puan");
    checkThrows<std::invalid_argument>([]() { Exam("Bad", 0.0, 50.0); }, "Exam weight == 0");
    checkThrows<std::invalid_argument>([]() { Exam("Bad", -20.0, 50.0); }, "Exam negatif weight");
    checkThrows<std::invalid_argument>([]() { Exam("Bad", 40.0, -5.0); }, "Exam negatif minScore");
    checkThrows<std::invalid_argument>([]() { Exam("Bad", 40.0, 105.0); }, "Exam 100 ustu minScore");

    // 2. Homework testleri
    Homework hw("HW1", 20.0, 20.0);
    check(hw.getName() == "HW1", "Homework::getName");
    check(approxEqual(hw.getWeight(), 20.0), "Homework::getWeight");
    check(approxEqual(hw.getMaxScore(), 20.0), "Homework::getMaxScore");
    check(approxEqual(hw.contribution(15.0), 15.0), "Homework::contribution(15/20)");
    check(hw.isPassing(0.0), "Homework::isPassing miras davranisi");

    checkThrows<std::invalid_argument>([&]() { hw.validateScore(21.0); }, "Homework maxScore ustu puan");
    checkThrows<std::invalid_argument>([]() { Homework("Bad", 20.0, 0.0); }, "Homework maxScore == 0");
    checkThrows<std::invalid_argument>([]() { Homework("Bad", 20.0, -10.0); }, "Homework negatif maxScore");

    // 3. Project testleri
    Project proj("Term Project", 40.0, 15.0);
    check(proj.getName() == "Term Project", "Project::getName");
    check(approxEqual(proj.getWeight(), 40.0), "Project::getWeight");
    check(approxEqual(proj.getMaxScore(), 115.0), "Project::getMaxScore(100 + bonus)");
    check(approxEqual(proj.contribution(100.0), 40.0), "Project::contribution(100)");
    check(approxEqual(proj.contribution(110.0), 44.0), "Project::contribution(110 bonuslu)");
    check(proj.isPassing(110.0), "Project::isPassing miras davranisi");

    checkThrows<std::invalid_argument>([&]() { proj.validateScore(116.0); }, "Project maxScore ustu puan");
    checkThrows<std::invalid_argument>([]() { Project("Bad", 40.0, -5.0); }, "Project negatif bonusLimit");

    // 4. Polimorfizm ve sanal destructor testi
    std::vector<Assessment*> items = { &midterm, &hw, &proj };
    double total = 0.0;
    total += items[0]->contribution(80.0);   // 32.0
    total += items[1]->contribution(15.0);   // 15.0
    total += items[2]->contribution(100.0);  // 40.0
    check(approxEqual(total, 87.0), "Polimorfik toplam katki == 87.0");

    Assessment* dynExam = new Exam("Final", 0.5, 40.0);
    check(approxEqual(dynExam->getMaxScore(), 100.0), "Assessment* -> Exam::getMaxScore");
    delete dynExam;

    std::cout << "\nSonuc: " << passedTests << " gecti, " << failedTests << " kaldi.\n";
    return failedTests == 0 ? 0 : 1;
}