/*
 * Dosya   : Instructor.cpp
 * Yazar   : Dilara Bas
 * Tarih   : 20.12.2026
 * Açıklama: User sınıfından türeyen Instructor sınıfının tanımı.
 *           Öğretim üyesinin unvanını tutar ve eğitmene özgü
 *           rol, menü ve bilgi yazdırma metotlarını sağlar.
 *           Menü, Menu sınıfının bir nesnesi olarak kurulur.
 */
#include <iostream>
#include <stdexcept>
#include <string>
#include "Instructor.h"
#include "Department.h"
#include "Course.h"
#include "Assessment.h"
#include "GradingPolicy.h"
#include "Exam.h"
#include "Homework.h"
#include "Project.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Menu.h"

using namespace std;

Instructor::Instructor(int id, const std::string& n, const std::string& un,
                       const std::string& pw, const std::string& t)
    : User(id, n, un, pw), title(t) {}

const std::string& Instructor::getTitle() const {
    return title;
}

std::string Instructor::getRole() const {
    return "Instructor";
}

Course* Instructor::chooseMyCourse(Department& dept) {
    int courseID = Menu::readValue<int>("Course ID: ");
    Course* c = dept.findCourse(courseID);
    if (c->getInstructor() != this) {
        throw logic_error("You are not the instructor of this course.");
    }
    return c;
}

void Instructor::showMenu(Department& dept) {
    Menu menu("=== Instructor Menu (" + getName() + ") ===");

    menu.addItem("Show my courses", [this, &dept]() {
        bool found = false;
        for (const Course* c : dept.getCourses()) {
            if (c->getInstructor() == this) {
                c->printProperties();
                found = true;
            }
        }
        if (!found) {
            cout << "No courses assigned to you.\n";
        }
    });

    menu.addItem("Add assessment", [this, &dept]() {
        Course* c = chooseMyCourse(dept);
        int type = Menu::readValue<int>("Type (1 = Exam, 2 = Homework, 3 = Project): ");
        if (type < 1 || type > 3) {
            cout << "Invalid type.\n";
            return;
        }
        string name = Menu::readValue<string>("Name: ");
        double weight = Menu::readValue<double>("Weight: ");

        Assessment* a = nullptr;
        if (type == 1) {
            double minScore = Menu::readValue<double>("Minimum passing score (0 = none): ");
            a = new Exam(name, weight, minScore);
        } else if (type == 2) {
            double maxScore = Menu::readValue<double>("Maximum score: ");
            a = new Homework(name, weight, maxScore);
        } else {
            double bonus = Menu::readValue<double>("Bonus limit: ");
            a = new Project(name, weight, bonus);
        }

        try {
            c->addAssessment(a);
        } catch (const exception&) {
            delete a;
            throw;
        }
        cout << "Assessment added.\n";
    });

    menu.addItem("Change grading policy", [this, &dept]() {
        Course* c = chooseMyCourse(dept);
        int type = Menu::readValue<int>("Policy (1 = Letter grade, 2 = Pass/Fail): ");
        GradingPolicy* p = nullptr;
        if (type == 1) {
            p = new LetterGrading();
        } else if (type == 2) {
            p = new PassFailGrading();
        } else {
            cout << "Invalid policy.\n";
            return;
        }

        try {
            c->setPolicy(p);
        } catch (const exception&) {
            delete p;
            throw;
        }
        cout << "Grading policy set.\n";
    });

    menu.addItem("Start score entry", [this, &dept]() {
        Course* c = chooseMyCourse(dept);
        c->startGrading();
        cout << "Score entry started.\n";
    });

    menu.addItem("Enter score", [this, &dept]() {
        Course* c = chooseMyCourse(dept);
        int studentID = Menu::readValue<int>("Student ID: ");
        int index = Menu::readValue<int>("Assessment number (0 = first): ");
        double score = Menu::readValue<double>("Score: ");
        c->enterScore(studentID, index, score);
        cout << "Score saved.\n";
    });

    menu.addItem("Finalize grades", [this, &dept]() {
        Course* c = chooseMyCourse(dept);
        c->finalizeGrades();
        cout << "Grades finalized.\n";
    });

    menu.addItem("Show grade list", [this, &dept]() {
        Course* c = chooseMyCourse(dept);
        c->printGradeList();
    });

    menu.addExitItem("Sign out");
    menu.run();
}

void Instructor::printProperties() const {
    cout << "Name: " << getName() << " | Title: " << getTitle() << "\n"
         << "UserID: " << getID() << " (" << getRole() << ")\n";
}
