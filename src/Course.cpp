/*
 * File        : Course.cpp
 * Author      : Fatma Ural
 * Date        : 20.12.2026
 * Description : Implements the Course class. This part contains the
 *               constructor, the getters and the status helpers. The rule
 *               methods (enrollment, assessments, score entry, grading)
 *               are added once the Enrollment, Assessment and GradingPolicy
 *               headers are available.
 */

#include "Course.h"

#include <stdexcept>

namespace {

    // Converts a status value to the text shown to the user.
    // Kept in this file only, so it does not appear in the public interface.
    std::string statusText(CourseStatus s) {
        switch (s) {
        case CourseStatus::Open:      return "Open";
        case CourseStatus::Grading:   return "Grading";
        case CourseStatus::Finalized: return "Finalized";
        }
        return "Unknown";
    }

}

// Creates a new course in the Open status with no assessments, enrollments or policy.
// Invalid basic values are rejected so that no broken course can exist.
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
    return static_cast<int>(enrollments.size());
}

// Returns the current status as display text.
std::string Course::statusToString() const {
    return statusText(status);
}

// Every rule method calls this first. If the course is not in the expected
// status, an exception is thrown before any data is changed (Rule 4).
void Course::requireStatus(CourseStatus expected, const std::string& operation) const {
    if (status != expected) {
        throw std::logic_error(
            operation + " is only allowed when the course is " + statusText(expected) +
            ". Current status: " + statusText(status) + ".");
    }
}
