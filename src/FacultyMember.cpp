#include <iostream>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include "FacultyMember.h"

// ===================== FacultyMember =====================
FacultyMember::FacultyMember(const std::string& memberID,
							 const std::string& name,
							 const std::string& email)
	: AbstractMember(memberID, name, email) {}

int FacultyMember::getMaxBorrowLimit() const { return 15; }
double FacultyMember::getFineMultiplier() const { return 0.5; }
int FacultyMember::getLoanPeriodDays() const { return 30; }
std::string FacultyMember::getMemberType() const { return "Faculty"; }