/*
 * Dosya   : main.cpp
 * Yazar   : Dilara Bas
 * Tarih   : 27.12.2026
 * Açıklama: Örnek verileri oluşturur ve kullanıcı giriş döngüsünü çalıştırır.
 */
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

#include "Course.h"
#include "Department.h"
#include "Instructor.h"
#include "Student.h"
#include "User.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"

void clearCin() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

void loadSampleData(Department& dept) {
    Instructor* ahmet = new Instructor(1, "Ahmet Yilmaz", "ahmet", "1111", "Assoc. Prof.");
    Instructor* zeynep = new Instructor(2, "Zeynep Kaya", "zeynep", "2222", "Dr.");
    dept.addUser(ahmet);
    dept.addUser(zeynep);

    Student* ali = new Student(1001, "Ali Kaya", "ali", "1234", 30);
    Student* ayse = new Student(1002, "Ayse Demir", "ayse", "1234", 30);
    Student* mehmet = new Student(1003, "Mehmet Can", "mehmet", "1234", 12);
    Student* elif = new Student(1004, "Elif Sahin", "elif", "1234", 30);
    Student* can = new Student(1005, "Can Oz", "can", "1234", 30);
    dept.addUser(ali);
    dept.addUser(ayse);
    dept.addUser(mehmet);
    dept.addUser(elif);
    dept.addUser(can);

    Course* oop = new Course(101, "OOP", 6, 40, ahmet);
    oop->addAssessment(new Exam("Midterm", 30, 0));
    oop->addAssessment(new Homework("Homework", 20, 10));
    oop->addAssessment(new Exam("Final", 50, 40));
    oop->setPolicy(new LetterGrading());
    dept.addCourse(oop);

    Course* ds = new Course(102, "DataStructures", 6, 35, ahmet);
    ds->addAssessment(new Exam("Midterm", 40, 0));
    ds->addAssessment(new Project("Project", 20, 10));
    ds->addAssessment(new Exam("Final", 40, 35));
    ds->setPolicy(new LetterGrading());
    dept.addCourse(ds);

    Course* math = new Course(103, "LinearAlgebra", 5, 30, zeynep);
    math->addAssessment(new Exam("Midterm", 35, 0));
    math->addAssessment(new Homework("Homework", 15, 100));
    math->addAssessment(new Exam("Final", 50, 40));
    math->setPolicy(new LetterGrading());
    dept.addCourse(math);

    Course* ethics = new Course(104, "Ethics", 3, 3, zeynep);
    ethics->addAssessment(new Homework("Essay", 30, 20));
    ethics->addAssessment(new Project("Project", 40, 0));
    ethics->addAssessment(new Exam("Final", 30, 0));
    ethics->setPolicy(new PassFailGrading());
    dept.addCourse(ethics);

    dept.enroll(ali, 101);
    dept.enroll(ayse, 101);
    dept.enroll(elif, 101);
    dept.enroll(ali, 102);
    dept.enroll(mehmet, 102);
    dept.enroll(can, 103);
    dept.enroll(elif, 103);
    dept.enroll(ayse, 104);
    dept.enroll(mehmet, 104);
    dept.enroll(can, 104);

    oop->startGrading();
    oop->enterScore(1001, 0, 70);
    oop->enterScore(1001, 1, 8);
    oop->enterScore(1001, 2, 60);
    oop->enterScore(1002, 0, 85);
    oop->enterScore(1002, 1, 10);
    oop->enterScore(1002, 2, 35);
    oop->enterScore(1004, 0, 92);
    oop->enterScore(1004, 1, 9);
    oop->enterScore(1004, 2, 88);
    oop->finalizeGrades();
}

int main() {
    Department dept("Computer Engineering");

    try {
        loadSampleData(dept);
    } catch (const std::exception& ex) {
        std::cout << "Sample data error: " << ex.what() << "\n";
        return 1;
    }

    std::cout << "=== Course Registration and Grading System ===\n";

    while (true) {
        std::cout << "\n1. Login\n0. Exit\nChoice: ";
        int mode = -1;
        if (!(std::cin >> mode)) {
            if (std::cin.eof()) {
                break;
            }
            clearCin();
            std::cout << "Invalid choice.\n";
            continue;
        }
        if (mode == 0) {
            break;
        }
        if (mode != 1) {
            continue;
        }

        std::string username, password;
        std::cout << "Username: ";
        std::cin >> username;
        std::cout << "Password: ";
        std::cin >> password;

        try {
            User* currentUser = dept.login(username, password);
            currentUser->printProperties();
            currentUser->showMenu(dept);
        } catch (const std::exception& ex) {
            std::cout << "Error: " << ex.what() << "\n";
        }
    }

    return 0;
}
