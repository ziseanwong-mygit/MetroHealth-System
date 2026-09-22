#ifndef PATIENT_HPP
#define PATIENT_HPP

#include <string>
using namespace std;

enum AgeGroup {
	PEDIATRICS,
	YOUNG_ADULT,
	EARLY_CAREER,
	LATE_CAREER,
	SENIOR,
	AGE_GROUP_COUNT
};

inline AgeGroup classifyAge(int age) {
	if (age <= 17) return PEDIATRICS;
	if (age <= 25) return YOUNG_ADULT;
	if (age <= 45) return EARLY_CAREER;
	if (age <= 60) return LATE_CAREER;
	return SENIOR;
}

inline string ageGroupLabel(AgeGroup g) {
	switch (g) {
		case PEDIATRICS:	return "Pediatrics (0-17)";
		case YOUNG_ADULT:	return "Young Adults (18-25)";
		case EARLY_CAREER:	return "Early Career (26-45)";
		case LATE_CAREER:	return "Late Career (46-60)";
		case SENIOR:		return "Senior (61-100)";
		default: 			return "Unknown";
	}
}

struct Patient {
	string	patientID;
	int		age;
	string	careType;
	int		lengthOfStay;
	double	baseCostPerHour;
	int		visitsPerYear;
	double	totalCost;
	AgeGroup ageGroup;

	Patient()
		:	age(0), lengthOfStay(0), baseCostPerHour(0.0), 
			visitsPerYear(0), totalCost(0.0), ageGroup(PEDIATRICS) {}

	void computeDerived() {
		totalCost = (double)lengthOfStay * baseCostPerHour * visitsPerYear;
		ageGroup = classifyAge(age);
	}
};

#endif