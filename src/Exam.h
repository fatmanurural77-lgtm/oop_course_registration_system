#pragma once
#include "Assessment.h"
#include<string>
class Exam : public Assessment {
private :
	double minScore;
public:
	Exam(const std::string& name, double weight, double minScore);

	double getMaxScore() override;
	double contribution(double score) override;
	bool isPassing(double score) override;


	



};
