/*
 * Dosya   : Test_Student.cpp
 * Yazar   : Dilara Bas
 * Tarih   : 27.12.2026
 * Açıklama: Student sınıfını test eder: kurucu kontrolü, getter'lar ve
 *           öğrenci menüsünden derse kayıt ile dersi bırakma.
 */
#include <iostream>
#include <sstream>
#include <stdexcept>
#include <string>
#include "Student.h"
#include "Instructor.h"
#include "Department.h"
#include "Course.h"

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

void runMenu(Student* s, Department& dept, const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    std::streambuf* oldIn = std::cin.rdbuf(in.rdbuf());
    std::streambuf* oldOut = std::cout.rdbuf(out.rdbuf());
    s->showMenu(dept);
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
}

void testConstructor() {
    Student s(1001, "Ali Kaya", "ali", "1234", 30);
    check(s.getMaxCredits() == 30, "getMaxCredits returns the credit limit");
    check(s.getRole() == "Student", "getRole returns Student");

    bool thrown = false;
    try {
        Student bad(1002, "Ayse Demir", "ayse", "1234", 0);
    } catch (const std::invalid_argument&) {
        thrown = true;
    }
    check(thrown, "max credits 0 throws invalid_argument");

    thrown = false;
    try {
        Student bad(1003, "Can Oz", "can", "1234", -5);
    } catch (const std::invalid_argument&) {
        thrown = true;
    }
    check(thrown, "negative max credits throws invalid_argument");
}

void testMenuEnrollAndDrop() {
    Department dept("Computer Engineering");
    Instructor* inst = new Instructor(1, "Ahmet Yilmaz", "ahmet", "1111", "Dr.");
    Student* s = new Student(1001, "Ali Kaya", "ali", "1234", 30);
    dept.addUser(inst);
    dept.addUser(s);
    Course* c = new Course(101, "OOP", 6, 40, inst);
    dept.addCourse(c);

    runMenu(s, dept, "2\n101\n5\n");
    check(c->isEnrolled(1001), "menu option 2 enrolls the student");

    runMenu(s, dept, "2\n101\n5\n");
    check(c->getEnrollmentCount() == 1, "enrolling twice from the menu does not add a second record");

    runMenu(s, dept, "3\n101\n5\n");
    check(!c->isEnrolled(1001), "menu option 3 drops the course");

    runMenu(s, dept, "abc\n9\n5\n");
    check(true, "invalid menu input does not crash the program");
}

int main() {
    std::cout << "=== Student Tests ===" << std::endl;
    testConstructor();
    testMenuEnrollAndDrop();
    std::cout << std::endl << passed << " passed, " << failed << " failed" << std::endl;
    return failed == 0 ? 0 : 1;
}