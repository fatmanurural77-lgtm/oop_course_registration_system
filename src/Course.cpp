/*
 * File        : Course.cpp
 * Author      : Fatma Ural
 * Date        : 24.12.2026
 * Description : Implements the Course class: construction, getters,
 *               status checks, assessments, enrollment, score entry and
 *               printing. Every rule method checks all of its conditions
 *               before changing any data, so a rejected operation leaves
 *               the course unchanged.
 */

#include "Course.h"
#include "Assessment.h"
#include "GradingPolicy.h"
#include "Instructor.h"
#include "Student.h"

#include <iomanip>
#include <iostream>
#include <stdexcept>

// Converts a status value to the text shown to the user.
std::string statusText(CourseStatus s) {
    if (s == CourseStatus::Open) {
        return "Open";
    }
    if (s == CourseStatus::Grading) {
        return "Grading";
    }
    return "Finalized";
}

// Creates a new course in the Open status with no assessments, enrollments
// or policy. Invalid basic values are rejected.
Course::Course(int courseID, const std::string& name, int credits, int capacity, Instructor* instructor)
    : courseID(courseID),
      name(name),
      credits(credits),
      capacity(capacity),
      status(CourseStatus::Open),
      instructor(instructor),
      policy(nullptr) {
    if (credits <= 0) {
        throw std::invalid_argument("Course credits must be greater than 0.");
    }
    if (capacity <= 0) {
        throw std::invalid_argument("Course capacity must be greater than 0.");
    }
    if (instructor == nullptr) {
        throw std::invalid_argument("A course must have an instructor.");
    }
}

// Deletes the assessments and the grading policy, which the course owns
// (composition). The instructor and the students are not deleted because
// they belong to the Department.
Course::~Course() {
    for (Assessment* a : assessments) {
        delete a;
    }
    delete policy;
}

// Getters

int Course::getID() const {
    return courseID;
}

const std::string& Course::getName() const {
    return name;
}

int Course::getCredits() const {
    return credits;
}

int Course::getCapacity() const {
    return capacity;
}

CourseStatus Course::getStatus() const {
    return status;
}

Instructor* Course::getInstructor() const {
    return instructor;
}

const std::vector<Assessment*>& Course::getAssessments() const {
    return assessments;
}

int Course::getEnrollmentCount() const {
    return enrollments.size();
}

std::string Course::statusToString() const {
    return statusText(status);
}

// Every rule method calls this first. If the course is not in the expected
// status, an exception is thrown before any data is changed (Rule 4).
void Course::requireStatus(CourseStatus expected, const std::string& operation) const {
    if (status != expected) {
        throw std::logic_error(operation + " is only allowed when the course is " +
                               statusText(expected) + ". Current status: " +
                               statusText(status) + ".");
    }
}

// Assessments

// Returns the sum of the weights of all assessments.
double Course::totalWeight() const {
    double total = 0.0;
    for (Assessment* a : assessments) {
        total += a->getWeight();
    }
    return total;
}

// Adds an assessment while the course is Open (Rule 4). The new total weight
// must not be more than 100 (Rule 3). If the assessment is added, the course
// deletes it later; if it is rejected, the caller must delete it.
void Course::addAssessment(Assessment* a) {
    if (a == nullptr) {
        throw std::invalid_argument("Assessment cannot be empty.");
    }
    requireStatus(CourseStatus::Open, "Adding an assessment");
    if (totalWeight() + a->getWeight() > 100) {
        throw std::runtime_error("The total weight of the assessments cannot be more than 100.");
    }
    assessments.push_back(a);
}

// Sets or changes the grading policy while the course is Open (Rule 4).
// The old policy is deleted. If the call is rejected, the caller must
// delete the new policy.
void Course::setPolicy(GradingPolicy* p) {
    if (p == nullptr) {
        throw std::invalid_argument("Grading policy cannot be empty.");
    }
    requireStatus(CourseStatus::Open, "Changing the grading policy");
    if (p == policy) {
        return;
    }
    delete policy;
    policy = p;
}

// Enrollment

// Enrolls a student while the course is Open (Rule 4). The student must not
// already be enrolled and the course must not be full (Rule 1). The credit
// limit (Rule 2) is checked by Department::enroll before this is called.
void Course::enroll(Student* s) {
    if (s == nullptr) {
        throw std::invalid_argument("Student cannot be empty.");
    }
    requireStatus(CourseStatus::Open, "Enrollment");
    if (isEnrolled(s->getID())) {
        throw std::runtime_error("The student is already enrolled in " + name + ".");
    }
    if (getEnrollmentCount() >= capacity) {
        throw std::runtime_error(name + " is full.");
    }
    enrollments.push_back(Enrollment(s));
}

// Removes a student from the course while the course is Open (Rule 4).
void Course::drop(int studentID) {
    requireStatus(CourseStatus::Open, "Dropping a course");
    for (size_t i = 0; i < enrollments.size(); i++) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            enrollments.erase(enrollments.begin() + i);
            return;
        }
    }
    throw std::out_of_range("The student is not enrolled in " + name + ".");
}

bool Course::isEnrolled(int studentID) const {
    return findEnrollment(studentID) != nullptr;
}

// Returns the student's enrollment, or nullptr if the student is not enrolled.
const Enrollment* Course::findEnrollment(int studentID) const {
    for (size_t i = 0; i < enrollments.size(); i++) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            return &enrollments[i];
        }
    }
    return nullptr;
}

// Same as findEnrollment, but the returned enrollment can be changed
// (used when entering scores).
Enrollment* Course::findEnrollmentForUpdate(int studentID) {
    for (size_t i = 0; i < enrollments.size(); i++) {
        if (enrollments[i].getStudent()->getID() == studentID) {
            return &enrollments[i];
        }
    }
    return nullptr;
}

// Score entry

// Moves the course from Open to Grading. The weights must add up to exactly
// 100 (Rule 3) and a grading policy must be set. Only after both checks pass
// are the score lists prepared and the status changed.
void Course::startGrading() {
    requireStatus(CourseStatus::Open, "Starting score entry");
    if (totalWeight() != 100) {
        throw std::runtime_error("Score entry can start only when the total weight is exactly 100.");
    }
    if (policy == nullptr) {
        throw std::logic_error("A grading policy must be set before score entry starts.");
    }
    int count = assessments.size();
    for (Enrollment& e : enrollments) {
        e.initScores(count);
    }
    status = CourseStatus::Grading;
}

// Saves a score while the course is in Grading (Rule 4). The student, the
// assessment number and the score are checked first. Each assessment decides
// which scores are valid with validateScore().
void Course::enterScore(int studentID, int index, double score) {
    requireStatus(CourseStatus::Grading, "Score entry");
    Enrollment* e = findEnrollmentForUpdate(studentID);
    if (e == nullptr) {
        throw std::out_of_range("The student is not enrolled in " + name + ".");
    }
    int count = assessments.size();
    if (index < 0 || index >= count) {
        throw std::out_of_range("Invalid assessment number.");
    }
    assessments[index]->validateScore(score);
    e->setScore(index, score);
}

// Moves the course from Grading to Finalized. For every student:
// 1. the average is calculated (Enrollment caps it at 100 and rounds it),
// 2. the passing conditions of all assessments are checked,
// 3. the grading policy turns the average into a letter grade.
void Course::finalizeGrades() {
    requireStatus(CourseStatus::Grading, "Finalizing grades");
    for (Enrollment& e : enrollments) {
        double average = e.calculateAverage(assessments);

        bool passed = true;
        const std::vector<double>& scores = e.getScores();
        for (size_t i = 0; i < assessments.size(); i++) {
            if (!assessments[i]->isPassing(scores[i])) {
                passed = false;
            }
        }

        e.setLetterGrade(policy->letterFor(average, passed));
    }
    status = CourseStatus::Finalized;
}

// Printing

// Prints one line with the course details, used in course lists.
void Course::printProperties() const {
    std::cout << courseID << "  " << name
              << " | " << credits << " credits"
              << " | " << instructor->getTitle() << " " << instructor->getName()
              << " | " << getEnrollmentCount() << "/" << capacity
              << " | " << statusToString() << std::endl;
}

// Prints every student's scores as a table. There is one column for each
// assessment. The average and the letter grade are shown only after the
// grades are finalized.
void Course::printGradeList() const {
    std::cout << courseID << " " << name << " (" << statusToString() << ")" << std::endl;

    std::cout << std::left << std::setw(8) << "No" << std::setw(16) << "Name";
    for (Assessment* a : assessments) {
        std::cout << std::setw(12) << a->getName();
    }
    std::cout << std::setw(10) << "Average" << "Grade" << std::endl;

    std::cout << std::fixed << std::setprecision(2);
    for (const Enrollment& e : enrollments) {
        std::cout << std::setw(8) << e.getStudent()->getID()
                  << std::setw(16) << e.getStudent()->getName();

        const std::vector<double>& scores = e.getScores();
        for (size_t i = 0; i < assessments.size(); i++) {
            if (i < scores.size()) {
                std::cout << std::setw(12) << scores[i];
            } else {
                std::cout << std::setw(12) << "-";
            }
        }

        if (status == CourseStatus::Finalized) {
            std::cout << std::setw(10) << e.getAverage() << e.getLetterGrade();
        } else {
            std::cout << std::setw(10) << "-" << "-";
        }
        std::cout << std::endl;
    }

    if (enrollments.empty()) {
        std::cout << "No students are enrolled." << std::endl;
    }
}
