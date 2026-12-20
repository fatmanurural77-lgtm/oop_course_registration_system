/*
 * File        : Course.h
 * Author      : Fatma Ural
 * Date        : 20.12.2026
 * Description : Declares the Course class, which represents a course offered
 *               during the semester, and the CourseStatus enum that holds its
 *               state. A course manages its enrollments, assessments and
 *               grading policy, and handles score entry and letter grading.
 */

#pragma once

#include <string>
#include <vector>
#include "Enrollment.h"

// These classes are only used through pointers, so their full definitions
// are not needed here. Forward declarations prevent circular includes.
class Instructor;
class Student;
class Assessment;
class GradingPolicy;

// Lifecycle of a course. The status only moves forward:
// Open -> Grading -> Finalized
enum class CourseStatus {
    Open,       // Enrollments, assessments and policy can be changed
    Grading,    // Only score entry is allowed
    Finalized   // Averages and letter grades are final
};

class Course {
private:
    int courseID;                          // Unique ID of the course (e.g. 101)
    std::string name;                      // Name of the course
    int credits;                           // Credits of the course
    int capacity;                          // Maximum number of students
    CourseStatus status;                   // Current status of the course
    Instructor* instructor;                // Instructor of the course (owned by Department)
    std::vector<Assessment*> assessments;  // Assessments of the course (owned by Course)
    std::vector<Enrollment> enrollments;   // Enrollments of the students in the course
    GradingPolicy* policy;                 // Grading policy (owned by Course)

    // Returns the sum of the weights of all assessments.
    double totalWeight() const;

    // Finds a student's enrollment for score entry; returns a modifiable pointer.
    Enrollment* findEnrollmentForUpdate(int studentID);

    // Rejects the operation with an exception if the course is not in the expected status.
    void requireStatus(CourseStatus expected, const std::string& operation) const;

public:
    // Creates the course in the Open status without a grading policy.
    Course(int courseID, const std::string& name, int credits, int capacity, Instructor* instructor);

    // Deletes the owned assessments and grading policy.
    ~Course();

    // Copying is disabled because Course owns its pointers;
    // otherwise two objects would try to delete the same memory.
    Course(const Course&) = delete;
    Course& operator=(const Course&) = delete;

    // Getters
    int getID() const;
    const std::string& getName() const;
    int getCredits() const;
    int getCapacity() const;
    CourseStatus getStatus() const;
    Instructor* getInstructor() const;
    const std::vector<Assessment*>& getAssessments() const;
    int getEnrollmentCount() const;

    // Returns whether the student is enrolled in this course.
    bool isEnrolled(int studentID) const;

    // Returns the student's enrollment, or nullptr if the student is not enrolled.
    const Enrollment* findEnrollment(int studentID) const;

    // Converts the status to display text (Open, Grading, Finalized).
    std::string statusToString() const;

    // Adds an assessment. The course must be Open and the total weight must not exceed 100.
    void addAssessment(Assessment* a);

    // Sets or replaces the grading policy. The course must be Open.
    void setPolicy(GradingPolicy* p);

    // Enrolls a student. The course must be Open, must not be full,
    // and the student must not already be enrolled.
    void enroll(Student* s);

    // Removes a student from the course. The course must be Open.
    void drop(int studentID);

    // Starts score entry (Open -> Grading). The total weight must be exactly 100
    // and a grading policy must be set.
    void startGrading();

    // Records the student's score for the assessment at the given index.
    // The course must be in Grading status and the score must be valid.
    void enterScore(int studentID, int index, double score);

    // Calculates averages and letter grades (Grading -> Finalized).
    void finalizeGrades();

    // Prints the scores, averages and letter grades of all students as a table.
    void printGradeList() const;

    // Prints the course details (ID, name, credits, instructor, enrollment, status).
    void printProperties() const;
};
