/*
 * Dosya   : Test_User.cpp
 * Yazar   : Dilara Bas
 * Tarih   : 27.12.2026
 * Açıklama: User sınıfının ortak metotlarını (getName, getID, checkAccount)
 *           ve sanal fonksiyonların User* üzerinden doğru sınıfı
 *           çağırdığını (çok biçimlilik) test eder.
 */
#include <iostream>
#include <string>
#include "User.h"
#include "Student.h"
#include "Instructor.h"

int passed = 0;
int failed = 0;

void check(bool condition, const std::string& testName) {
    if (condition) {
        passed++;
        std::cout << "[PASS] " << testName << std::endl;
    } else {
        failed++;
        std::cout << "[FAIL] " << testName << std::endl;
    }
}

void testGetters() {
    Student s(1001, "Ali Kaya", "ali", "1234", 30);
    check(s.getID() == 1001, "getID returns the user ID");
    check(s.getName() == "Ali Kaya", "getName returns the full name, not the username");
}

void testCheckAccount() {
    Student s(1001, "Ali Kaya", "ali", "1234", 30);
    check(s.checkAccount("ali", "1234"), "correct username and password are accepted");
    check(!s.checkAccount("ali", "0000"), "wrong password is rejected");
    check(!s.checkAccount("veli", "1234"), "wrong username is rejected");
    check(!s.checkAccount("", ""), "empty username and password are rejected");
}

void testPolymorphism() {
    User* u1 = new Student(1001, "Ali Kaya", "ali", "1234", 30);
    User* u2 = new Instructor(1, "Ahmet Yilmaz", "ahmet", "1111", "Dr.");
    check(u1->getRole() == "Student", "getRole through User* calls Student version");
    check(u2->getRole() == "Instructor", "getRole through User* calls Instructor version");
    delete u1;
    delete u2;
}

int main() {
    std::cout << "=== User Tests ===" << std::endl;
    testGetters();
    testCheckAccount();
    testPolymorphism();
    std::cout << std::endl << passed << " passed, " << failed << " failed" << std::endl;
    return failed == 0 ? 0 : 1;
}