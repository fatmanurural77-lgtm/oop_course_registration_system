/*
- Dosya   : Student.cpp
- Yazar   : Dilara Bas
- Tarih   : 20.12.2026
- Açıklama: User sınıfından türeyen Student sınıfının tanımı.
-           Öğrencinin maksimum kredi sınırını tutar ve öğrenciye
-           özgü rol, menü ve bilgi yazdırma metotlarını sağlar.
 */
#include <iostream>
#include <limits>
#include <stdexcept>
#include "Student.h"
#include "User.h"
#include "Enrollment.h"
#include "Department.h"
#include "Course.h"

using namespace std;

namespace {
void clearStudentCin() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}
} // namespace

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
    int choice = 0;
    while (choice != 5) {
        cout << "\n--- Student Menu ---\n";
        cout << "1. list courses\n";
        cout << "2. enroll in the course\n";
        cout << "3. drop the course\n";
        cout << "4. show courses and grades\n";
        cout << "5. sign out\n";
        cout << "your choice: ";

        if (!(cin >> choice)) {
            clearStudentCin();
            cout << "enter a number between 1-5\n";
            choice = 0;
            continue;
        }

        switch (choice) {
        case 1: {
            const auto& courses = dept.getCourses();
            if (courses.empty()) {
                cout << "No courses available.\n";
                break;
            }
            for (const Course* c : courses) {
                if (c != nullptr) {
                    c->printProperties();
                }
            }
            break;
        }
        case 2: {
            int courseID = 0;
            cout << "Enter course ID: ";
            if (!(cin >> courseID)) {
                clearStudentCin();
                cout << "Invalid course ID.\n";
                break;
            }
            try {
                dept.enroll(this, courseID);
                cout << "Enrolled successfully.\n";
            } catch (const exception& ex) {
                cout << "Error: " << ex.what() << "\n";
            }
            break;
        }
        case 3: {
            int courseID = 0;
            cout << "Enter course ID to drop: ";
            if (!(cin >> courseID)) {
                clearStudentCin();
                cout << "Invalid course ID.\n";
                break;
            }
            try {
                Course* c = dept.findCourse(courseID);
                c->drop(getID());
                cout << "Dropped course successfully.\n";
            } catch (const exception& ex) {
                cout << "Error: " << ex.what() << "\n";
            }
            break;
        }
        case 4: {
            const auto& courses = dept.getCourses();
            cout << "Total credits: " << dept.totalCredits(getID())
                 << " / " << maxCredits << "\n";
            bool any = false;
            for (const Course* c : courses) {
                if (c != nullptr && c->isEnrolled(getID())) {
                    any = true;
                    c->printProperties();
                    if (const Enrollment* e = c->findEnrollment(getID())) {
                        if (c->getStatus() == CourseStatus::Finalized) {
                            cout << "   Average: " << e->getAverage()
                                 << " | Grade: " << e->getLetterGrade() << "\n";
                        } else {
                            cout << "   Status: " << c->statusToString()
                                 << " (grades not finalized yet)\n";
                        }
                    }
                }
            }
            if (!any) {
                cout << "You are not enrolled in any course.\n";
            }
            break;
        }
        case 5:
            cout << "Signing out...\n";
            break;
        default:
            cout << "enter a number between 1-5\n";
            break;
        }
    }
}

void Student::printProperties() const {
    cout << "Name: " << getName() << endl;
    cout << "Userid: " << getID() << " (" << getRole() << ")" << endl;
}
   