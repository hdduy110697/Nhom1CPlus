#include <iostream>
#include <cmath>
#include <iomanip>
#include <algorithm>
#include "AbstractMember.h"
#include "StudentMember.h"
#include "FacultyMember.h"

// ===================== AbstractMember =====================
AbstractMember::AbstractMember(const std::string& memberID,
							   const std::string& name,
							   const std::string& email)
	: memberID(memberID), name(name), email(email), borrowedResourcesCount(0) {}

std::string AbstractMember::getMemberID() const { return memberID; }
std::string AbstractMember::getName() const { return name; }
std::string AbstractMember::getEmail() const { return email; }
int AbstractMember::getBorrowedResourcesCount() const { return borrowedResourcesCount; }

bool AbstractMember::canBorrow() const {
	return borrowedResourcesCount < getMaxBorrowLimit();
}

void AbstractMember::increaseBorrowed() {
	if (canBorrow()) borrowedResourcesCount++;
}

void AbstractMember::decreaseBorrowed() {
	if (borrowedResourcesCount > 0) borrowedResourcesCount--;
}

// ===================== StudentMember =====================
StudentMember::StudentMember(const std::string& memberID,
							 const std::string& name,
							 const std::string& email)
	: AbstractMember(memberID, name, email) {}

int StudentMember::getMaxBorrowLimit() const { return 3; }
double StudentMember::getFineMultiplier() const { return 1.0; }
int StudentMember::getLoanPeriodDays() const { return 14; }
std::string StudentMember::getMemberType() const { return "Sinh vien"; }

// ===================== FacultyMember =====================
FacultyMember::FacultyMember(const std::string& memberID,
							 const std::string& name,
							 const std::string& email)
	: AbstractMember(memberID, name, email) {}

int FacultyMember::getMaxBorrowLimit() const { return 10; }
double FacultyMember::getFineMultiplier() const { return 0.5; }
int FacultyMember::getLoanPeriodDays() const { return 30; }
std::string FacultyMember::getMemberType() const { return "Giang vien"; }
