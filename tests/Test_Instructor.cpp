/*
 * Dosya   : Test_Instructor.cpp
 * Yazar   : Dilara Bas
 * Tarih   : 27.12.2026
 * Açıklama: Instructor sınıfını test eder: getter'lar ve öğretim üyesi
 *           menüsünden değerlendirme ekleme, politika seçme, not girişi
 *           ve notları sonuçlandırma.
 */
#include <iostream>
#include <sstream>
#include <string>
#include "Instructor.h"
#include "Student.h"
#include "Department.h"
#include "Course.h"
#include "Enrollment.h"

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

void runMenu(Instructor* inst, Department& dept, const std::string& input) {
    std::istringstream in(input);
    std::ostringstream out;
    std::streambuf* oldIn = std::cin.rdbuf(in.rdbuf());
    std::streambuf* oldOut = std::cout.rdbuf(out.rdbuf());
    inst->showMenu(dept);
    std::cin.rdbuf(oldIn);
    std::cout.rdbuf(oldOut);
}

void testGetters() {
    Instructor inst(1, "Ahmet Yilmaz", "ahmet", "1111", "Assoc. Prof.");
    check(inst.getTitle() == "Assoc. Prof.", "getTitle returns the title");
    check(inst.getRole() == "Instructor", "getRole returns Instructor");
    check(inst.getName() == "Ahmet Yilmaz", "getName returns the full name");
}

void testMenuFullCourse() {
    Department dept("Computer Engineering");
    Instructor* inst = new Instructor(1, "Ahmet Yilmaz", "ahmet", "1111", "Dr.");
    Student* s = new Student(1001, "Ali Kaya", "ali", "1234", 30);
    dept.addUser(inst);
    dept.addUser(s);
    Course* c = new Course(101, "OOP", 6, 40, inst);
    dept.addCourse(c);
    dept.enroll(s, 101);

    runMenu(inst, dept, "2\n101\n1\nMidterm\n30\n0\n8\n");
    runMenu(inst, dept, "2\n101\n2\nHomework\n20\n10\n8\n");
    runMenu(inst, dept, "2\n101\n1\nFinal\n50\n40\n8\n");
    check(c->getAssessments().size() == 3, "menu option 2 adds assessments");

    runMenu(inst, dept, "2\n101\n3\nExtra\n10\n5\n8\n");
    check(c->getAssessments().size() == 3, "assessment over total weight 100 is rejected");

    runMenu(inst, dept, "3\n101\n1\n8\n");
    runMenu(inst, dept, "4\n101\n8\n");
    check(c->getStatus() == CourseStatus::Grading, "menu options 3 and 4 set policy and start grading");

    runMenu(inst, dept, "5\n101\n1001\n0\n70\n5\n101\n1001\n1\n8\n5\n101\n1001\n2\n60\n8\n");
    runMenu(inst, dept, "6\n101\n8\n");
    check(c->getStatus() == CourseStatus::Finalized, "menu option 6 finalizes the grades");

    const Enrollment* e = c->findEnrollment(1001);
    check(e != nullptr && e->getAverage() == 67.0, "average is 67.00 for scores 70, 8, 60");
    check(e != nullptr && e->getLetterGrade() == "DC", "letter grade is DC");
}

void testMenuOtherInstructor() {
    Department dept("Computer Engineering");
    Instructor* ahmet = new Instructor(1, "Ahmet Yilmaz", "ahmet", "1111", "Dr.");
    Instructor* zeynep = new Instructor(2, "Zeynep Kaya", "zeynep", "2222", "Dr.");
    dept.addUser(ahmet);
    dept.addUser(zeynep);
    Course* c = new Course(101, "OOP", 6, 40, ahmet);
    dept.addCourse(c);

    runMenu(zeynep, dept, "2\n101\n1\nMidterm\n30\n0\n8\n");
    check(c->getAssessments().empty(), "an instructor cannot change another instructor's course");
}

int main() {
    std::cout << "=== Instructor Tests ===" << std::endl;
    testGetters();
    testMenuFullCourse();
    testMenuOtherInstructor();
    std::cout << std::endl << passed << " passed, " << failed << " failed" << std::endl;
    return failed == 0 ? 0 : 1;
}