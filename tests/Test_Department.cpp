/*
 * File        : Test_Department.cpp
 * Author      : Esma Eylul Kayikci
 * Date        : 24.12.2026
 * Description : Standalone unit test program for the Department class.
 */

#include "Department.h"
#include "Student.h"
#include "Instructor.h"
#include "Course.h"
#include "LetterGrading.h"
#include <cassert>
#include <iostream>
#include <stdexcept>

int main()
{
	Department dept("Computer Engineering");
	assert(dept.getName() == "Computer Engineering");

    Instructor* inst = new Instructor(2001, "Dr. Mehmet Demir", "mdemir", "pass123", "Dr.");
    Student* stu1 = new Student(1001, "Ali Kaya", "akaya", "12345", 6);
    Student* stu2 = new Student(1002, "Ayse Demir", "ademir", "54321", 30);

    Course* c1 = new Course(101, "OOP I", 4, 30, inst);
    c1->setPolicy(new LetterGrading());
    Course* c2 = new Course(102, "Data Structures", 4, 30, inst);
    c2->setPolicy(new LetterGrading());

    // Null pointer checks for addUser and addCourse.
    bool threwNullUser = false;
    try {
        dept.addUser(nullptr);
    }
    catch (const std::invalid_argument&) {
        threwNullUser = true;
    }
    assert(threwNullUser);

    bool threwNullCourse = false;
    try {
        dept.addCourse(nullptr);
    }
    catch (const std::invalid_argument&) {
        threwNullCourse = true;
    }
    assert(threwNullCourse);

    dept.addUser(inst);
    dept.addUser(stu1);
    dept.addUser(stu2);
    dept.addCourse(c1);
    dept.addCourse(c2);

    // Login tests (valid and invalid).
    User* loggedIn = dept.login("akaya", "12345");
    assert(loggedIn == stu1);

    bool loginFailed = false;
    try {
        dept.login("akaya", "wrong");
    }
    catch (const std::out_of_range&) {
        loginFailed = true;
    }
    assert(loginFailed);

    // findCourse tests (existing and missing).
    Course* found = dept.findCourse(101);
    assert(found == c1);

    bool courseMissing = false;
    try {
        dept.findCourse(999);
    }
    catch (const std::out_of_range&) {
        courseMissing = true;
    }
    assert(courseMissing);

    // Credit limit enforcement (stu1 maxCredits = 6).
    dept.enroll(stu1, 101);
    assert(dept.totalCredits(1001) == 4);

    bool threwCreditLimit = false;
    try {
        dept.enroll(stu1, 102);
    }
    catch (const std::runtime_error&) {
        threwCreditLimit = true;
    }
    assert(threwCreditLimit);
    assert(dept.totalCredits(1001) == 4);

    // Missing course enrollment should throw out_of_range (from findCourse).
    bool threwMissingCourse = false;
    try {
        dept.enroll(stu2, 999);
    }
    catch (const std::out_of_range&) {
        threwMissingCourse = true;
    }
    assert(threwMissingCourse);

    std::cout << "Test_Department passed." << std::endl;
    return 0;
}