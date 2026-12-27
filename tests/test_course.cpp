/*
 * File        : test_course.cpp
 * Author      : Fatma Ural
 * Date        : 24.12.2026
 * Description : Test program for the Course class. Each test builds a small
 *               course and checks one rule or calculation: capacity, duplicate
 *               enrollment, weight limit, status order, score validation and
 *               the instructor's grade example (67.00 DC and FF).
 */

#include "Course.h"
#include "Exam.h"
#include "Homework.h"
#include "Instructor.h"
#include "LetterGrading.h"
#include "PassFailGrading.h"
#include "Student.h"

#include <iostream>
#include <stdexcept>
#include <string>

int passedCount = 0;
int failedCount = 0;

// Prints PASS or FAIL for one check and counts the result.
void check(bool condition, const std::string& description) {
    if (condition) {
        std::cout << "PASS  " << description << std::endl;
        passedCount++;
    } else {
        std::cout << "FAIL  " << description << std::endl;
        failedCount++;
    }
}

// Adds the assessments from the project description:
// Midterm (Exam, 30%), Homework (20%, out of 10), Final (Exam, 50%, minScore 40).
void addExampleAssessments(Course& course) {
    course.addAssessment(new Exam("Midterm", 30, 0));
    course.addAssessment(new Homework("Homework", 20, 10));
    course.addAssessment(new Exam("Final", 50, 40));
}

// Enters the scores from the project description for two students.
void enterExampleScores(Course& course) {
    course.enterScore(1001, 0, 70);
    course.enterScore(1001, 1, 8);
    course.enterScore(1001, 2, 60);
    course.enterScore(1002, 0, 85);
    course.enterScore(1002, 1, 10);
    course.enterScore(1002, 2, 35);
}

void testCapacityAndDuplicates(Instructor* instructor, Student* ali, Student* ayse, Student* mehmet) {
    std::cout << "Rule 1: capacity and single enrollment" << std::endl;
    Course course(101, "Object Oriented Programming I", 4, 2, instructor);

    course.enroll(ali);
    check(course.getEnrollmentCount() == 1, "a student can enroll");

    bool rejected = false;
    try {
        course.enroll(ali);
    } catch (const std::exception& e) {
        rejected = true;
    }
    check(rejected, "the same student cannot enroll twice");

    course.enroll(ayse);
    rejected = false;
    try {
        course.enroll(mehmet);
    } catch (const std::exception& e) {
        rejected = true;
    }
    check(rejected, "a full course rejects a new student");
    check(course.getEnrollmentCount() == 2, "a rejected enrollment changes nothing");

    course.drop(1001);
    check(!course.isEnrolled(1001), "a student can drop the course");
}

void testWeightLimit(Instructor* instructor) {
    std::cout << std::endl << "Rule 3: total weight" << std::endl;
    Course course(102, "Data Structures", 4, 10, instructor);
    course.addAssessment(new Exam("Midterm", 30, 0));
    course.addAssessment(new Homework("Homework", 20, 10));

    Exam* tooHeavy = new Exam("Final", 60, 0);
    bool rejected = false;
    try {
        course.addAssessment(tooHeavy);
    } catch (const std::exception& e) {
        rejected = true;
        delete tooHeavy;
    }
    check(rejected, "a total above 100 is rejected");
    check(course.getAssessments().size() == 2, "a rejected assessment is not added");

    course.setPolicy(new LetterGrading());
    rejected = false;
    try {
        course.startGrading();
    } catch (const std::exception& e) {
        rejected = true;
    }
    check(rejected, "score entry cannot start when the total is 50");
    check(course.getStatus() == CourseStatus::Open, "the course stays Open");
}

void testStatusOrder(Instructor* instructor, Student* ali, Student* ayse) {
    std::cout << std::endl << "Rule 4: status order" << std::endl;
    Course course(103, "Algorithms", 3, 10, instructor);
    addExampleAssessments(course);
    course.enroll(ali);

    bool rejected = false;
    try {
        course.enterScore(1001, 0, 70);
    } catch (const std::exception& e) {
        rejected = true;
    }
    check(rejected, "scores cannot be entered while Open");

    rejected = false;
    try {
        course.startGrading();
    } catch (const std::exception& e) {
        rejected = true;
    }
    check(rejected, "score entry cannot start without a policy");

    course.setPolicy(new LetterGrading());
    course.startGrading();
    check(course.getStatus() == CourseStatus::Grading, "startGrading moves the course to Grading");

    rejected = false;
    try {
        course.enroll(ayse);
    } catch (const std::exception& e) {
        rejected = true;
    }
    check(rejected, "enrollment is closed during Grading");

    course.finalizeGrades();
    check(course.getStatus() == CourseStatus::Finalized, "finalizeGrades moves the course to Finalized");

    rejected = false;
    try {
        course.enterScore(1001, 0, 80);
    } catch (const std::exception& e) {
        rejected = true;
    }
    check(rejected, "scores cannot change after Finalized");
}

void testScoreValidation(Instructor* instructor, Student* ali) {
    std::cout << std::endl << "Score validation" << std::endl;
    Course course(104, "Discrete Mathematics", 3, 10, instructor);
    addExampleAssessments(course);
    course.enroll(ali);
    course.setPolicy(new LetterGrading());
    course.startGrading();

    bool rejected = false;
    try {
        course.enterScore(1001, 1, 12);
    } catch (const std::exception& e) {
        rejected = true;
    }
    check(rejected, "12 is rejected for a homework out of 10");
    check(course.findEnrollment(1001)->getScores()[1] == 0, "a rejected score is not saved");

    rejected = false;
    try {
        course.enterScore(1001, 5, 50);
    } catch (const std::exception& e) {
        rejected = true;
    }
    check(rejected, "an invalid assessment number is rejected");

    rejected = false;
    try {
        course.enterScore(9999, 0, 50);
    } catch (const std::exception& e) {
        rejected = true;
    }
    check(rejected, "a student who is not enrolled is rejected");
}

void testLetterGrading(Instructor* instructor, Student* ali, Student* ayse) {
    std::cout << std::endl << "Grade calculation (example from the project description)" << std::endl;
    Course course(101, "Object Oriented Programming I", 4, 40, instructor);
    addExampleAssessments(course);
    course.enroll(ali);
    course.enroll(ayse);
    course.setPolicy(new LetterGrading());
    course.startGrading();
    enterExampleScores(course);
    course.finalizeGrades();

    check(course.findEnrollment(1001)->getAverage() == 67.00, "70, 8, 60 gives an average of 67.00");
    check(course.findEnrollment(1001)->getLetterGrade() == "DC", "67.00 is DC");
    check(course.findEnrollment(1002)->getAverage() == 63.00, "85, 10, 35 gives an average of 63.00");
    check(course.findEnrollment(1002)->getLetterGrade() == "FF", "a final below minScore gives FF");

    std::cout << std::endl;
    course.printGradeList();
}

void testPassFail(Instructor* instructor, Student* ali, Student* ayse) {
    std::cout << std::endl << "Pass/fail policy" << std::endl;
    Course course(105, "Engineering Ethics", 2, 40, instructor);
    addExampleAssessments(course);
    course.enroll(ali);
    course.enroll(ayse);
    course.setPolicy(new PassFailGrading());
    course.startGrading();
    enterExampleScores(course);
    course.finalizeGrades();

    check(course.findEnrollment(1001)->getLetterGrade() == "YT", "67.00 with all conditions met is YT");
    check(course.findEnrollment(1002)->getLetterGrade() == "YZ", "a failed condition is YZ");
}

int main() {
    Instructor instructor(1, "Ayse Yilmaz", "ayilmaz", "pass", "Dr.");
    Student ali(1001, "Ali Kaya", "akaya", "12345", 30);
    Student ayse(1002, "Ayse Demir", "ademir", "12345", 30);
    Student mehmet(1003, "Mehmet Can", "mcan", "12345", 30);

    testCapacityAndDuplicates(&instructor, &ali, &ayse, &mehmet);
    testWeightLimit(&instructor);
    testStatusOrder(&instructor, &ali, &ayse);
    testScoreValidation(&instructor, &ali);
    testLetterGrading(&instructor, &ali, &ayse);
    testPassFail(&instructor, &ali, &ayse);

    std::cout << std::endl << passedCount << " passed, " << failedCount << " failed" << std::endl;
    return 0;
}
