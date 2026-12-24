/*
 * File        : Department.cpp
 * Author      : Esma Eylul Kayikci
 * Date        : 24.12.2026
 * Description : Implements the Department class, which holds the users and
 *               courses of the department and handles login, course lookup,
 *               credit-checked enrollment and total credit calculation.
 */

#include "Department.h"
#include "User.h"
#include "Student.h"
#include "Course.h"
#include <iostream>
#include <stdexcept>

Department::Department(const std::string& deptName) : name(deptName), users(), courses() {}

Department::~Department()
{
	// Releases owned user and course pointers when the department is destroyed.
	for (User* u : users) {
		delete u;
	}
	users.clear();

	for (Course* c : courses) {
		delete c;
	}
	courses.clear();
}

void Department::addUser(User* user)
{
	if (user == nullptr) {
		throw std::invalid_argument("User pointer cannot be null.");
	}
	users.push_back(user);
}

void Department::addCourse(Course* course)
{
	if (course == nullptr) {
		throw std::invalid_argument("Course pointer cannot be null.");
	}
	courses.push_back(course);
}

User* Department::login(const std::string& user, const std::string& pass)
{
	// Iterates through registered users and returns the matching account, or nullptr.
	for (User* u : users) {
		if (u != nullptr) {
			if (u->checkAccount(user, pass)) {
				return u;
			}
		}
	}
	std::cout << "Invalid username or password." << std::endl;
	return nullptr;
}

Course* Department::findCourse(int courseID)
{
	// Finds a course by ID; returns nullptr if no matching course exists.
	for (Course* c : courses) {
		if (c != nullptr) {
			if (c->getID() == courseID) {
				return c;
			}
		}
	}
	std::cout << "Course not found (ID: " << courseID << ")." << std::endl;
	return nullptr;
}

void Department::enroll(Student* s, int courseID)
{
	if (s == nullptr) {
		throw std::invalid_argument("Invalid student pointer.");
	}

	Course* course = findCourse(courseID);
	if (course == nullptr) {
		throw std::runtime_error("Enrollment failed: Course does not exist.");
	}

	// Enforces the credit limit before delegating enrollment to the course.
	int currentCredits = totalCredits(s->getID());
	if (currentCredits + course->getCredits() > s->getMaxCredits()) {
		throw std::runtime_error("Enrollment failed: Maximum credit limit exceeded.");
	}

	course->enroll(s);
}

int Department::totalCredits(int studentID) const
{
	// Sums credits across all courses where the student is currently enrolled.
	int sum = 0;

	for (const Course* c : courses) {
		if (c == nullptr) {
			continue;
		}
		if (c->hasStudent(studentID)) {
			sum += c->getCredits();
		}
	}

	return sum;
}

const std::string& Department::getName() const
{
	return name;
}

const std::vector<User*>& Department::getUsers() const
{
	return users;
}

const std::vector<Course*>& Department::getCourses() const
{
	return courses;
}