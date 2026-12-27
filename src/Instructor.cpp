/*
- Dosya   : Instructor.cpp
- Yazar   : Dilara Bas
- Tarih   : 20.12.2026
- Açıklama: User sınıfından türeyen Instructor sınıfının tanımı.
-           Öğretim üyesinin unvanını tutar ve eğitmene özgü
-           rol, menü ve bilgi yazdırma metotlarını sağlar.
 */
#include <iostream>
#include <limits>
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


using namespace std;

namespace {
void clearInstructorCin() {
    cin.clear();
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
}

int readInt(const char* prompt) {
    int val = 0;
    cout << prompt;
    if (!(cin >> val)) {
        clearInstructorCin();
        throw invalid_argument("Invalid integer input.");
    }
    return val;
}
} // namespace

Instructor::Instructor(int id, const std::string& n, const std::string& un,
                       const std::string& pw, const std::string& t)
    : User(id, n, un, pw), title(t) {}

const std::string& Instructor::getTitle() const {
    return title;
}

std::string Instructor::getRole() const {
    return "Instructor";
}

void Instructor::showMenu(Department& dept) {
    int choice = 0;
    while (choice != 8) {
        cout << "\n=== Instructor Menu (" << getName() << ") ===\n"
             << "1. Show my courses\n"
             << "2. Add assessment\n"
             << "3. Change grading policy\n"
             << "4. Start note entry\n"
             << "5. Enter note\n"
             << "6. Finalize notes\n"
             << "7. Show notes list\n"
             << "8. Sign out\n"
             << "Enter your choice: ";

        if (!(cin >> choice)) {
            clearInstructorCin();
            cout << "Enter a number between 1-8.\n";
            choice = 0;
            continue;
        }

        try {
            switch (choice) {
            case 1: {
                bool found = false;
                for (const Course* c : dept.getCourses()) {
                    if (c != nullptr && c->getInstructor() == this) {
                        c->printProperties();
                        found = true;
                    }
                }
                if (!found) {
                    cout << "No courses assigned to you.\n";
                }
                break;
            }
            case 2: {
                int courseID = readInt("Course ID: ");
                Course* c = dept.findCourse(courseID);
                if (c->getInstructor() != this) {
                    cout << "You are not the instructor of this course.\n";
                    break;
                }

                int type = readInt("Type (1 = Exam, 2 = Homework, 3 = Project): ");
                string name;
                cout << "Name: ";
                cin >> name;
                double weight = 0.0;
                cout << "Weight: ";
                if (!(cin >> weight)) {
                    clearInstructorCin();
                    throw invalid_argument("Invalid weight.");
                }
                double extra = 0.0;
                if (type == 1) {
                    cout << "Minimum passing score (0 = none): ";
                } else if (type == 2) {
                    cout << "Maximum score: ";
                } else if (type == 3) {
                    cout << "Bonus limit: ";
                } else {
                    cout << "Invalid type.\n";
                    break;
                }
                if (!(cin >> extra)) {
                    clearInstructorCin();
                    throw invalid_argument("Invalid number.");
                }
                Assessment* a = nullptr;
                if (type == 1) {
                    a = new Exam(name, weight, extra);
                } else if (type == 2) {
                    a = new Homework(name, weight, extra);
                } else {
                    a = new Project(name, weight, extra);
                }
                try {
                    c->addAssessment(a);
                } catch (const exception&) {
                    delete a;
                    throw;
                }
                cout << "Assessment added.\n";
                break;
            }
            case 3: {
                int courseID = readInt("Course ID: ");
                Course* c = dept.findCourse(courseID);
                if (c->getInstructor() != this) {
                    cout << "You are not the instructor of this course.\n";
                    break;
                }

                int type = readInt("Policy (1 = Letter grade, 2 = Pass/Fail): ");
                GradingPolicy* p = nullptr;
                if (type == 1) {
                    p = new LetterGrading();
                } else if (type == 2) {
                    p = new PassFailGrading();
                } else {
                    cout << "Invalid policy.\n";
                    break;
                }
                try {
                    c->setPolicy(p);
                } catch (const exception&) {
                    delete p;
                    throw;
                }
                cout << "Grading policy set.\n";
                break;
            }
            case 4: {
                int courseID = readInt("Course ID: ");
                Course* c = dept.findCourse(courseID);
                if (c->getInstructor() != this) {
                    cout << "You are not the instructor of this course.\n";
                    break;
                }
                c->startGrading();
                cout << "Grading started.\n";
                break;
            }
            case 5: {
                int courseID = readInt("Course ID: ");
                int studentID = readInt("Student ID: ");
                int index = readInt("Assessment index (0-based): ");
                double score = 0.0;
                cout << "Score: ";
                if (!(cin >> score)) {
                    clearInstructorCin();
                    throw invalid_argument("Invalid score.");
                }
                Course* c = dept.findCourse(courseID);
                if (c->getInstructor() != this) {
                    cout << "You are not the instructor of this course.\n";
                    break;
                }
                c->enterScore(studentID, index, score);
                cout << "Score saved.\n";
                break;
            }
            case 6: {
                int courseID = readInt("Course ID: ");
                Course* c = dept.findCourse(courseID);
                if (c->getInstructor() != this) {
                    cout << "You are not the instructor of this course.\n";
                    break;
                }
                c->finalizeGrades();
                cout << "Grades finalized.\n";
                break;
            }
            case 7: {
                int courseID = readInt("Course ID: ");
                Course* c = dept.findCourse(courseID);
                if (c->getInstructor() != this) {
                    cout << "You are not the instructor of this course.\n";
                    break;
                }
                c->printGradeList();
                break;
            }
            case 8:
                cout << "Signing out...\n";
                break;
            default:
                cout << "Enter a number between 1-8.\n";
                break;
            }
        } catch (const exception& ex) {
            cout << "Error: " << ex.what() << "\n";
        }
    }
}

void Instructor::printProperties() const {
    cout << "Name: " << getName() << " | Title: " << getTitle() << "\n"
         << "UserID: " << getID() << " (" << getRole() << ")\n";
}