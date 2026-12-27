/*
 * Dosya   : Student.cpp
 * Yazar   : Dilara Bas
 * Tarih   : 20.12.2026
 * Açıklama: User sınıfından türeyen Student sınıfının tanımı.
 *           Öğrencinin maksimum kredi sınırını tutar ve öğrenciye
 *           özgü rol, menü ve bilgi yazdırma metotlarını sağlar.
 *           Menü, Menu sınıfının bir nesnesi olarak kurulur.
 */
#include <iostream>
#include <stdexcept>
#include "Student.h"
#include "Enrollment.h"
#include "Department.h"
#include "Course.h"
#include "Menu.h"

using namespace std;

Student::Student(int id, const std::string& n, const std::string& un, const std::string& pw, int mc)
    : User(id, n, un, pw), maxCredits(mc) {
    if (mc <= 0) {
        throw std::invalid_argument("Max credits must be greater than 0.");
    }
}

int Student::getMaxCredits() const {
    return maxCredits;
}

std::string Student::getRole() const {
    return "Student";
}

void Student::showMenu(Department& dept) {
    Menu menu("--- Student Menu (" + getName() + ") ---");

    menu.addItem("List courses", [&dept]() {
        if (dept.getCourses().empty()) {
            cout << "No courses available.\n";
            return;
        }
        for (const Course* c : dept.getCourses()) {
            c->printProperties();
        }
    });

    menu.addItem("Enroll in a course", [this, &dept]() {
        int courseID = Menu::readValue<int>("Enter course ID: ");
        dept.enroll(this, courseID);
        cout << "Enrolled successfully.\n";
    });

    menu.addItem("Drop a course", [this, &dept]() {
        int courseID = Menu::readValue<int>("Enter course ID to drop: ");
        Course* c = dept.findCourse(courseID);
        c->drop(getID());
        cout << "Dropped course successfully.\n";
    });

    menu.addItem("Show my courses and grades", [this, &dept]() {
        cout << "Total credits: " << dept.totalCredits(getID()) << " / " << maxCredits << "\n";
        bool any = false;
        for (const Course* c : dept.getCourses()) {
            const Enrollment* e = c->findEnrollment(getID());
            if (e == nullptr) {
                continue;
            }
            any = true;
            c->printProperties();
            if (c->getStatus() == CourseStatus::Finalized) {
                cout << "   Average: " << e->getAverage() << " | Grade: " << e->getLetterGrade() << "\n";
            } else {
                cout << "   Grades are not finalized yet.\n";
            }
        }
        if (!any) {
            cout << "You are not enrolled in any course.\n";
        }
    });

    menu.addExitItem("Sign out");
    menu.run();
}

void Student::printProperties() const {
    cout << "Name: " << getName() << endl;
    cout << "Userid: " << getID() << " (" << getRole() << ")" << endl;
}
