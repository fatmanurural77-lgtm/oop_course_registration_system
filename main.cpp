#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>

#include "Course.h"
#include "Department.h"
#include "Instructor.h"
#include "Student.h"
#include "User.h"

namespace {
void clearCin() {
    std::cin.clear();
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}
} // namespace

int main() {
    Department dept("Computer Engineering");

    // Department::~Department() bu nesneleri otomatik siler; dışarıda delete etme.
    Student* s1 = new Student(1, "Dilara Bas", "dilara", "1234", 24);
    Instructor* inst1 = new Instructor(2, "Ahmet Yilmaz", "ahmet", "abcd", "Assoc. Prof.");

    dept.addUser(s1);
    dept.addUser(inst1);

    // Course constructor imzası (id, name, credits, capacity, instructor*) ile uyumlu.
    dept.addCourse(new Course(101, "OOP", 6, 40, inst1));
    dept.addCourse(new Course(102, "Data Structures", 6, 35, inst1));

    while (true) {
        std::cout << "\n1. Login\n0. Exit\nChoice: ";
        int mode = -1;
        if (!(std::cin >> mode)) {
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
