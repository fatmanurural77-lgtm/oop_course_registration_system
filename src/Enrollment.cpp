/*
 * File        : Enrollment.cpp
 * Author      : Esma Eylul Kayikci
 * Date        : 24.12.2026
 * Description : Implements the Enrollment class. This part contains the
 *				 constructor, the getters and the status helpers. The rule
 *				 methods (enrollment, assessments, score entry, grading)
 *				 are added once the Enrollment, Assessment and GradingPolicy
 *				 headers are available.
 */

#include "Enrollment.h"
#include "Assessment.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>

// Validates the student pointer before storing the enrollment.
Enrollment::Enrollment(Student* s) : student(s), scores(), average(0.0), letterGrade("")
{
	if (student == nullptr) {
		throw std::invalid_argument("A valid student pointer is required for enrollment.");
	}
}

// Checks the assessment index and expands the scores vector with zeros if needed.
void Enrollment::setScore(int index, double score)
{
	if (index < 0) {
		throw std::out_of_range("Assessment index cannot be negative.");
	}

	std::size_t idx = static_cast<std::size_t>(index);
	if (idx >= scores.size()) {
		scores.resize(idx + 1, 0.0);
	}

	scores[idx] = score;
}

// Initializes the scores vector with default 0.0 entries for each assessment.
void Enrollment::initScores(int count)
{
	if (count < 0) {
		throw std::invalid_argument("Assessment count cannot be negative.");
	}

	scores.assign(static_cast<std::size_t>(count), 0.0);
}

double Enrollment::calculateAverage(const std::vector<Assessment*>& assessments)
{
	double total = 0.0;

	// Sums each assessment contribution, treating missing entries as 0.0.
	for (std::size_t i = 0; i < assessments.size(); ++i) {
		Assessment* assessment = assessments[i];
		if (assessment == nullptr) {
			continue;
		}

		double score = 0.0;
		if (i < scores.size()) {
			score = scores[i];
		}
		else {
			score = 0.0;
		}

		total += assessment->contribution(score);
	}

	// Clamps the final average to [0, 100] and rounds it to two decimal places.
	if (total > 100.0) {
		total = 100.0;
	}
	if (total < 0.0) {
		total = 0.0;
	}

	average = std::round(total * 100.0) / 100.0;
	return average;
}

void Enrollment::setLetterGrade(const std::string& g)
{
	letterGrade = g;
}

Student* Enrollment::getStudent() const
{
	return student;
}

double Enrollment::getAverage() const
{
	return average;
}

const std::string& Enrollment::getLetterGrade() const
{
	return letterGrade;
}

const std::vector<double>& Enrollment::getScores() const
{
	return scores;
}