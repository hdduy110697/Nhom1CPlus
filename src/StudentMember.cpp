#include <iostream>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include "StudentMember.h"

// ===================== StudentMember =====================
StudentMember::StudentMember(const std::string& memberID,
							 const std::string& name,
							 const std::string& email)
	: AbstractMember(memberID, name, email) {}

int StudentMember::getMaxBorrowLimit() const { return 5; }
double StudentMember::getFineMultiplier() const { return 1.0; }
int StudentMember::getLoanPeriodDays() const { return 14; }
std::string StudentMember::getMemberType() const { return "Student"; }