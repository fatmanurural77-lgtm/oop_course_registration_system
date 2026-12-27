/*
 * File        : Test_Enrollment.cpp
 * Author      : Esma Eylul Kayikci
 * Date        : 24.12.2026
 * Description : Standalone unit test program for the Enrollment class.
 */

#include "Enrollment.h"
#include "Assessment.h"
#include "Student.h"
#include <cassert>
#include <cmath>
#include <iostream>
#include <stdexcept>
#include <vector>

namespace
{
	// Simple stub assessment to test contribution without external dependencies.
	class StubAssessment : public Assessment
	{
		private:
			double maxScore;
			double factor;

		public:
            StubAssessment(const std::string& n, double w, double maxS, double f)
                : Assessment(n, w), maxScore(maxS), factor(f) {
            }

            double getMaxScore() const override {
                return maxScore;
            }

            void validateScore(double score) const override {
                if (score < 0.0 || score > maxScore) {
                    throw std::out_of_range("Score out of range.");
                }
            }

            double contribution(double score) const override {
                return score * factor;
            }
	};

    bool approxEqual(double a, double b)
    {
        return std::fabs(a - b) < 1e-6;
    }
}

int main()
{
    Student student(1001, "Ali Kaya", "akaya", "12345", 30);

    // Null student pointer should throw invalid_argument.
    bool threwNullStudent = false;
    try {
        Enrollment invalidEnrollment(nullptr);
    }
    catch (const std::invalid_argument&) {
        threwNullStudent = true;
    }
    assert(threwNullStudent);

    // initScores and setScore checks.
    Enrollment enrollment(&student);
    enrollment.initScores(3);
    assert(enrollment.getScores().size() == 3);
    assert(approxEqual(enrollment.getScores()[0], 0.0));

    enrollment.setScore(0, 70.0);
    enrollment.setScore(1, 8.0);
    enrollment.setScore(2, 60.0);
    assert(approxEqual(enrollment.getScores()[0], 70.0));
    assert(approxEqual(enrollment.getScores()[2], 60.0));

    // Negative index should throw out_of_range.
    bool threwNegativeIndex = false;
    try {
        enrollment.setScore(-1, 50.0);
    }
    catch (const std::out_of_range&) {
        threwNegativeIndex = true;
    }
    assert(threwNegativeIndex);

    // calculateAverage with sample contributions (21 + 16 + 30 = 67.00).
    StubAssessment midterm("Midterm", 30.0, 100.0, 0.30);
    StubAssessment homework("Homework", 20.0, 10.0, 2.00);
    StubAssessment finalExam("Final", 50.0, 100.0, 0.50);

    std::vector<Assessment*> assessments;
    assessments.push_back(&midterm);
    assessments.push_back(&homework);
    assessments.push_back(&finalExam);

    double avg = enrollment.calculateAverage(assessments);
    assert(approxEqual(avg, 67.0));
    assert(approxEqual(enrollment.getAverage(), 67.0));

    // Clamp above 100 check.
    enrollment.setScore(0, 100.0);
    enrollment.setScore(1, 10.0);
    enrollment.setScore(2, 100.0);
    double clampedAvg = enrollment.calculateAverage(assessments);
    assert(approxEqual(clampedAvg, 100.0));

    // Letter grade setter/getter check.
    enrollment.setLetterGrade("DC");
    assert(enrollment.getLetterGrade() == "DC");

    std::cout << "test_enrollment passed." << std::endl;
    return 0;
}






